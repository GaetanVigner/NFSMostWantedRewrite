# Native rewrites

The title's own slow code replaced natively, one entry each: what it was, the evidence, the expected and measured
effect.

## 1. The deferred-command worker's Sleep(0) handshake (src/frame_handshake.cpp; on by default, `--nfsmw_handshake_native=false` for the title's loops)

What the title does: once a frame sub_82441EF0 fills a command queue (0x82909650, run entry by entry by sub_823C8290)
and stores 1 in 0x82A2CF40. sub_82441CF0 starts a thread for 82441CC8 (EA's thread wrapper 8261A3A8, then the CRT's
thread start 82850668, the address the runtime logs for it), then becomes the worker itself: sub_82441B60 loops
Sleep(0) while that word is 0, runs the queue, stores 0. Before touching what the queue uses, sub_82441DB0 (4 callers:
82441050, 8245F8C8, 824F8128, 82506078) loops Sleep(0) while the word is 1. No event or semaphore exists: the only
signal is the word. These two loops are the image's only direct Sleep(0) calls.

Evidence (untimed verify run, nfsmw_010.log): "zero delays: thread 4096 (start 82850668) spent 88% of a second in
them, 1,192,211 calls, longest run 28.6 ms".

Replacement (handler review 2026-12-23: bind the loops, not Sleep): sub_82441B60 (the worker's entry, which never
returns) and sub_82441DB0 are bound whole in src/frame_handshake.cpp, their statements kept from the recompiled code
(timing reports through sub_8262DC20 included) except the two waits, which block on a host condition variable while
the word keeps its value. sub_82441EF0 runs its own code, then notifies; the worker notifies right after it stores 0.
Only those two functions write 0x82A2CF40 (searched: every store to it in the generated code). A 2 ms timed wait
covers a missed notification. Sleep itself is untouched.

Expected (Quick Race bench, lot G or R, 4 cores):
- Sleep(0) from the worker: ~1.2 M calls/s -> about 2 a frame; the "zero delays" log line gone.
- Host CPU: up to one core less (the worker's spin), so more headroom for the sim and GPU threads on 4 cores.
- FPS and 1% lows (uncapped bench: no input frame cap, --any360_gpu_vblank_hz=1000, --vsync=false): up when the
  spin competed with the sim and GPU threads for the 4 allowed cores. A regression would show as a lower FPS from the
  condition variable's wake latency (tens of microseconds a frame against an immediate Sleep(0) return).

Switch: `--nfsmw_handshake_native` (default true since 2026-12-25; it was false until the proof below) picks the rewrite or the title's own loops at launch, read once,
so one executable runs both arms. The default flips to true only if the A/B wins with no hitch and the check below
proves the rewrite.

Check: `--nfsmw_handshake_check=true` checks the handoff's rules from outside the three functions, in both arms: 1 is
stored only when the word was 0; sub_82441DB0 returns (worker running) only once the word is not 1 and the queue is
empty; on, the worker takes each 1 exactly once. Every 5 s a line "handshake: N cycles, D different" gives the totals.
The proof is the native arm's last line with N well above zero and 0 different, the title's arm giving the same
cycles a frame (cycles over frames, from the FPS lines of the same log) on the same route.

Proof (2026-12-25, exe-hscheck: port e30d644 on Any360 0.1.1391, race route 300 s, lot R, untimed): native arm
"handshake: 3173 cycles, 0 different" (3,228 returns, 3,171 of them waited, 3,172 worker cycles: each 1 taken once);
title's arm 3,185 cycles, 0 different. Cycles a frame over the last 100 s: 0.929 (native) vs 0.938 (title's code).
A/B 2+2 (exe-hs, Any360 0.1.1324, lot R timed, uncapped, 220-290 s; PC freezes present): FPS 35.22 -> 35.38 (+0.4%),
1% low 17.79 -> 18.61, game CPU 1.24 -> 0.68 cores (-45%), Sleep(0) 1.43 M/s -> 0; 0 frames presented in all four.

Seen so far (untimed, not a measure): on the Quick Race route, 300 s, the 0.1.1204 verify run with the rewrite had no
"zero delays" or "spin pacing" line; the 0.1.1224 smoke run without it had 300 and 29 (boot: thread 8 at 81%; race:
thread 4096 at ~80%, up to 2.9 M Sleep(0) a second).

Bench: bench_ab.ps1 (scratch), 5 + 5 launches alternated off / on on one timed lane window, Quick Race; ranked by
bench_rank.py (Mann-Whitney on the launch means of FPS, 1% low, CPU cores, Sleep(0) calls a second).
