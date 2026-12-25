# Need for Speed: Most Wanted: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1439 (721e4d42). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 306 | 353 | 87% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel); the controller calls under Any360's input lock |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU); intro movies, menus and a Quick Race drawn through `any360::gfx`; the pad prompts on Any360's glyph sets |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 49,376 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 31 | 6,109 | 0.5% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 306 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 1,050 | 2,041,401 | 0.05% | PowerPC instructions of the original |

## System calls

The 353 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 43 | 0 | 0 | 0 | 0 | 3 | 0 | 46 |
| files | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 15 |
| objects | 26 | 0 | 0 | 0 | 0 | 0 | 0 | 26 |
| threads | 33 | 0 | 0 | 0 | 0 | 0 | 0 | 33 |
| memory | 19 | 0 | 0 | 0 | 0 | 0 | 0 | 19 |
| xam | 131 | 0 | 0 | 0 | 0 | 29 | 0 | 160 |
| input | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 4 |
| audio | 25 | 0 | 0 | 0 | 0 | 0 | 0 | 25 |
| video | 10 | 0 | 0 | 15 | 0 | 0 | 0 | 25 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | any360 |
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `KeEnableFpuExceptions` | any360 |
| stateless | xboxkrnl | `RtlCaptureContext` | any360 |
| stateless | xboxkrnl | `RtlCompareMemory` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlInitUnicodeString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `XeCryptAesEcb` | any360 |
| stateless | xboxkrnl | `XeCryptAesKey` | any360 |
| stateless | xboxkrnl | `XeCryptBnQwNeRsaKeyGen` | stub |
| stateless | xboxkrnl | `XeCryptBnQwNeRsaPrvCrypt` | stub |
| stateless | xboxkrnl | `XeCryptBnQwNeRsaPubCrypt` | any360 |
| stateless | xboxkrnl | `XeCryptBnQw_SwapDwQwLeBe` | any360 |
| stateless | xboxkrnl | `XeCryptRandom` | any360 |
| stateless | xboxkrnl | `XeCryptRc4Ecb` | any360 |
| stateless | xboxkrnl | `XeCryptRc4Key` | any360 |
| stateless | xboxkrnl | `XeCryptShaFinal` | any360 |
| stateless | xboxkrnl | `XeCryptShaInit` | any360 |
| stateless | xboxkrnl | `XeCryptShaUpdate` | any360 |
| stateless | xboxkrnl | `XeKeysGetKey` | any360 |
| stateless | xboxkrnl | `XeKeysGetKeyProperties` | any360 |
| stateless | xboxkrnl | `XeKeysQwNeRsaPrvCrypt` | stub |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| stateless | xboxkrnl | `vsprintf` | any360 |
| files | xboxkrnl | `FscGetCacheElementCount` | any360 |
| files | xboxkrnl | `FscSetCacheElementCount` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtCreateIoCompletion` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtRemoveIoCompletion` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtSetIoCompletion` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| objects | xboxkrnl | `KePulseEvent` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtPulseEvent` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtSignalAndWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObLookupThreadByThreadId` | any360 |
| objects | xboxkrnl | `ObOpenObjectByName` | any360 |
| objects | xboxkrnl | `ObOpenObjectByPointer` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeSetDisableBoostThread` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KeTryToAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfLowerIrql` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtQueueApcThread` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `NtSuspendThread` | any360 |
| threads | xboxkrnl | `NtYieldExecution` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `ExAllocatePool` | any360 |
| memory | xboxkrnl | `ExAllocatePoolWithTag` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryAllocationSize` | any360 |
| memory | xboxkrnl | `MmQueryStatistics` | any360 |
| memory | xboxkrnl | `MmSetAddressProtect` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtProtectVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xam | `NetDll_WSACancelOverlappedIO` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSACloseEvent` | any360 |
| xam | xam | `NetDll_WSACreateEvent` | any360 |
| xam | xam | `NetDll_WSAEventSelect` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAGetOverlappedResult` | any360 |
| xam | xam | `NetDll_WSARecv` | any360 |
| xam | xam | `NetDll_WSARecvFrom` | any360 |
| xam | xam | `NetDll_WSAResetEvent` | any360 |
| xam | xam | `NetDll_WSASend` | any360 |
| xam | xam | `NetDll_WSASendTo` | any360 |
| xam | xam | `NetDll_WSASetEvent` | any360 |
| xam | xam | `NetDll_WSASetLastError` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_WSAWaitForMultipleEvents` | any360 |
| xam | xam | `NetDll_XNetCleanup` | any360 |
| xam | xam | `NetDll_XNetConnect` | any360 |
| xam | xam | `NetDll_XNetCreateKey` | any360 |
| xam | xam | `NetDll_XNetDnsLookup` | any360 |
| xam | xam | `NetDll_XNetDnsRelease` | any360 |
| xam | xam | `NetDll_XNetGetBroadcastVersionStatus` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetDebugXnAddr` | any360 |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetOpt` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetInAddrToServer` | any360 |
| xam | xam | `NetDll_XNetInAddrToString` | any360 |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | any360 |
| xam | xam | `NetDll_XNetQosGetListenStats` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetQosServiceLookup` | any360 |
| xam | xam | `NetDll_XNetRandom` | any360 |
| xam | xam | `NetDll_XNetRegisterKey` | stub |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetSetOpt` | stub |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetTsAddrToInAddr` | any360 |
| xam | xam | `NetDll_XNetUnregisterInAddr` | any360 |
| xam | xam | `NetDll_XNetUnregisterKey` | stub |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll_XNetXnAddrToMachineId` | any360 |
| xam | xam | `NetDll_XnpCapture` | stub |
| xam | xam | `NetDll_XnpConfig` | stub |
| xam | xam | `NetDll_XnpConfigUPnP` | stub |
| xam | xam | `NetDll_XnpEthernetInterceptRecv` | stub |
| xam | xam | `NetDll_XnpEthernetInterceptSetCallbacks` | stub |
| xam | xam | `NetDll_XnpEthernetInterceptXmit` | stub |
| xam | xam | `NetDll_XnpGetActiveSocketList` | stub |
| xam | xam | `NetDll_XnpGetConfigStatus` | stub |
| xam | xam | `NetDll_XnpGetVlanXboxName` | stub |
| xam | xam | `NetDll_XnpLoadConfigParams` | stub |
| xam | xam | `NetDll_XnpLoadMachineAccount` | stub |
| xam | xam | `NetDll_XnpLogonClearQEvent` | stub |
| xam | xam | `NetDll_XnpLogonGetQFlags` | stub |
| xam | xam | `NetDll_XnpLogonGetQVals` | stub |
| xam | xam | `NetDll_XnpLogonGetStatus` | any360 |
| xam | xam | `NetDll_XnpLogonSetPState` | stub |
| xam | xam | `NetDll_XnpLogonSetQEvent` | stub |
| xam | xam | `NetDll_XnpLogonSetQFlags` | stub |
| xam | xam | `NetDll_XnpLogonSetQVals` | stub |
| xam | xam | `NetDll_XnpNoteSystemTime` | stub |
| xam | xam | `NetDll_XnpRegisterKeyForCallerType` | stub |
| xam | xam | `NetDll_XnpSaveConfigParams` | stub |
| xam | xam | `NetDll_XnpSaveMachineAccount` | stub |
| xam | xam | `NetDll_XnpSetVlanXboxName` | stub |
| xam | xam | `NetDll_XnpUnregisterKeyForCallerType` | stub |
| xam | xam | `NetDll___WSAFDIsSet` | any360 |
| xam | xam | `NetDll_accept` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_getpeername` | any360 |
| xam | xam | `NetDll_getsockname` | any360 |
| xam | xam | `NetDll_getsockopt` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_listen` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_recvfrom` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_sendto` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_shutdown` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `Refresh` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XMsgSystemProcessCall` | any360 |
| xam | xam | `XNetLogonGetMachineID` | any360 |
| xam | xam | `XNetLogonGetTitleID` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreate` | any360 |
| xam | xam | `XamContentCreateDeviceEnumerator` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentDelete` | any360 |
| xam | xam | `XamContentFlush` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentGetDeviceName` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamContentGetLicenseMask` | any360 |
| xam | xam | `XamContentGetThumbnail` | any360 |
| xam | xam | `XamContentInstall` | any360 |
| xam | xam | `XamContentLaunchImage` | any360 |
| xam | xam | `XamContentSetThumbnail` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderGetLaunchData` | any360 |
| xam | xam | `XamLoaderGetLaunchDataSize` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderSetLaunchData` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamParseGamerTileKey` | any360 |
| xam | xam | `XamReadTileToTexture` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowAchievementsUI` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowFriendRequestUI` | any360 |
| xam | xam | `XamShowFriendsUI` | any360 |
| xam | xam | `XamShowGameInviteUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowKeyboardUI` | any360 |
| xam | xam | `XamShowMarketplaceUI` | any360 |
| xam | xam | `XamShowMessageBoxUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowMessageComposeUI` | any360 |
| xam | xam | `XamShowMessagesUI` | any360 |
| xam | xam | `XamShowPlayerReviewUI` | any360 |
| xam | xam | `XamShowPlayersUI` | any360 |
| xam | xam | `XamShowQuickChatUI` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamShowSigninUIp` | any360 |
| xam | xam | `XamShowVoiceMailUI` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserCreateAchievementEnumerator` | any360 |
| xam | xam | `XamUserCreatePlayerEnumerator` | stub |
| xam | xam | `XamUserCreateStatsEnumerator` | any360 |
| xam | xam | `XamUserGetMembershipTierFromXUID` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetOnlineCountryFromXUID` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xam | `XamUserWriteProfileSettings` | any360 |
| xam | xam | `XamWriteGamerTile` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetKeystrokeEx` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | any360 |
| audio | xboxkrnl | `XAudioQueryDriverPerformance` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMABlockWhileInUse` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMADisableContext` | any360 |
| audio | xboxkrnl | `XMAEnableContext` | any360 |
| audio | xboxkrnl | `XMAGetOutputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMAGetOutputBufferWriteOffset` | any360 |
| audio | xboxkrnl | `XMAInitializeContext` | any360 |
| audio | xboxkrnl | `XMAIsInputBuffer0Valid` | any360 |
| audio | xboxkrnl | `XMAIsInputBuffer1Valid` | any360 |
| audio | xboxkrnl | `XMAIsOutputBufferValid` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer0` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer0Valid` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer1` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer1Valid` | any360 |
| audio | xboxkrnl | `XMASetInputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMASetLoopData` | any360 |
| audio | xboxkrnl | `XMASetOutputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMASetOutputBufferValid` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetGraphicsAsicID` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEDRAM` | unbound |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQuerySystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU); intro movies, menus and a Quick Race drawn through `any360::gfx`; the pad prompts on Any360's glyph sets.

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| code 827xxxxx | game | 1,460 | 260,866 | 0 | 0 | 1,460 | 0% |
| code 822xxxxx | game | 7,349 | 256,634 | 0 | 0 | 7,349 | 0% |
| code 824xxxxx | game | 8,481 | 256,424 | 0 | 0 | 8,481 | 0% |
| code 821xxxxx | game | 10,221 | 255,821 | 0 | 0 | 10,221 | 0% |
| code 823xxxxx | game | 10,422 | 243,158 | 0 | 0 | 10,422 | 0% |
| code 825xxxxx | game | 6,059 | 217,784 | 0 | 0 | 6,059 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 1,841 | 135,566 | 1 | 0 | 1,840 | 0.05% |
| code 828xxxxx | game | 2,152 | 115,349 | 0 | 0 | 2,152 | 0% |
| code 826xxxxx | game | 1,913 | 88,222 | 0 | 0 | 1,913 | 0% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 887 | 48,034 | 0 | 0 | 887 | 0% |
| C runtime (CRT) | library | 700 | 37,895 | 17 | 0 | 683 | 2.4% |
| XDK D3D runtime | library | 1,237 | 37,170 | 3 | 0 | 1,234 | 0.2% |
| XDK audio (XAudio, XMA) | library | 1,131 | 32,927 | 7 | 0 | 1,124 | 0.6% |
| code 820xxxxx | game | 1,319 | 32,317 | 0 | 0 | 1,319 | 0% |
| Lua 5.0 | middleware | 306 | 12,613 | 0 | 0 | 306 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 313 | 10,621 | 3 | 0 | 310 | 1.0% |

<details><summary>The 31 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `82587C80` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82588068` | XDK D3D runtime | 67 | `D3dState` | xdk_natives.cpp |
| `825A23A8` | XDK D3D runtime | 30 | `D3dState` | xdk_natives.cpp |
| `8262ECA0` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `8262ECF0` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `8267BB08` | XDK D3DX and XGraphics (shader compiler) | 137 | `PngReadFilterRow` | xdk_natives.cpp |
| `826B9458` | C runtime (CRT) | 5 | `CrtTolower` | xdk_natives.cpp |
| `826B9470` | C runtime (CRT) | 23 | `CrtStrncpy` | xdk_natives.cpp |
| `826B94D0` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `826B94E8` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `826B9870` | C runtime (CRT) | 145 | `CrtAtan2` | xdk_natives.cpp |
| `826BB0B0` | C runtime (CRT) | 8 | `CrtFinite` | xdk_natives.cpp |
| `826BB0D0` | C runtime (CRT) | 17 | `CrtIsnan` | xdk_natives.cpp |
| `826BB468` | C runtime (CRT) | 19 | `CrtStrncat` | xdk_natives.cpp |
| `826BC0C0` | C runtime (CRT) | 15 | `CrtStrchr` | xdk_natives.cpp |
| `826BD840` | C runtime (CRT) | 131 | `CrtStrrchr` | xdk_natives.cpp |
| `826C0558` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `826C0580` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `826C05F8` | C runtime (CRT) | 33 | `CrtSptype` | xdk_natives.cpp |
| `828501F8` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `828502E0` | C runtime (CRT) | 5 | `CrtToupper` | xdk_natives.cpp |
| `828502F8` | C runtime (CRT) | 23 | `CrtWcsncpy` | xdk_natives.cpp |
| `82850588` | C runtime (CRT) | 17 | `CrtWcscmp` | xdk_natives.cpp |
| `828612E8` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82861350` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `828613B8` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82861420` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82861488` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `828614F0` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82861558` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `8289DB70` | XAPI (Win32 layer over the kernel and XAM) | 107 | `XMemSet` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
