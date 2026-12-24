# Native rewrites

The title's own slow code replaced natively, one entry each: what it was, the evidence, the expected and measured
effect.

## 1. The deferred-command worker's Sleep(0) handshake (src/frame_handshake.cpp; drafted, not built)

What the title does: once a frame sub_82441EF0 fills a command queue (0x82909650, run entry by entry by sub_823C8290)
and stores 1 in 0x82A2CF40. A worker thread (sub_82441B60, started through the CRT's thread start 82850668, whose
address is the one the runtime logs) loops Sleep(0) while that word is 0, runs the queue, stores 0. Before touching
what the queue uses, sub_82441DB0 (4 callers: 82441050, 8245F8C8, 824F8128, 82506078) loops Sleep(0) while the word is
1. No event or semaphore exists: the only signal is the word.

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

Bench: bench_ab.ps1 (scratch), 5 + 5 launches alternated base / fix on one timed lane window, Quick Race; ranked by
bench_rank.py (Mann-Whitney on the launch means of FPS, 1% low, CPU cores, Sleep(0) calls a second).
