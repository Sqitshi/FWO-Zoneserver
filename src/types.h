#ifndef _FWONLINE_TYPES_H_
#define _FWONLINE_TYPES_H_

#include <stdint.h>
#include <stddef.h>

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned int DWORD;
typedef unsigned long long QWORD;
typedef int BOOL;
typedef void* MEMHANDLE;
typedef int _UNKNOWN;

/* Forward declarations - alle Klassen */
typedef struct CProc CProc;
typedef struct CMemPage CMemPage;
typedef struct tMemCacheObject tMemCacheObject;
typedef struct _tMemCacheObject _tMemCacheObject;
typedef struct CMatrix CMatrix;
typedef struct CVector CVector;
typedef struct CTimer CTimer;
typedef struct FWLogClient FWLogClient;
typedef struct CCommsMgr CCommsMgr;
typedef struct CSession CSession;
typedef struct CAI CAI;
typedef struct CNPCAttribute CNPCAttribute;
typedef struct CNPCAttAccess CNPCAttAccess;
typedef struct CSpawnMgr CSpawnMgr;
typedef struct CSceneMgr CSceneMgr;
typedef struct CGS CGS;
typedef struct CVM CVM;
typedef struct CMTimer CMTimer;
typedef struct CPathFinder CPathFinder;
typedef struct VKY_SCENE_tBoundingBox VKY_SCENE_tBoundingBox;
typedef struct Connection Connection;
typedef struct CScene CScene;
typedef struct CIndoorScene CIndoorScene;
typedef struct CLandscapeScene CLandscapeScene;
typedef struct CMemMgr CMemMgr;
typedef struct CMemAccess CMemAccess;
typedef struct CMemObject CMemObject;
typedef struct CDBAccess CDBAccess;
typedef struct CLog CLog;
typedef struct CLogFilter CLogFilter;
typedef struct CSpawnPoint CSpawnPoint;
typedef struct CEffectElement CEffectElement;
typedef struct CWayPointMgr CWayPointMgr;
typedef struct CWayPointSceneMgr CWayPointSceneMgr;
typedef struct NPCPoolMgr NPCPoolMgr;

// CProcMgr structure - 11860 bytes
struct CProcMgr {
    void* pProcList;           // 0
    void* pProcTail;           // 4
    int iCurrPID;              // 8
    void* pLog;                // 12
    int ipipe_fd;              // 16
    void* m_pCommsMgr;         // 20
    void* m_pMemMgr;           // 24
    void* m_pTaskMgr;          // 28
    void* m_pEventMgr;         // 32
    void* m_pSceneMgr;         // 36
    void* m_pAI;               // 40
    char m_ProcCmdsMem[20];    // 44
    int m_iMemID;              // 64
    int iStatus;               // 68
    int m_iReady;              // 72
    char ZoneInfo[264];        // 76
    void* m_pDBAccess;         // 340
    char db_mutex[24];         // 344
    int fExit;                 // 368
    char SysProcCtrlBlk[11480];// 372
    int m_iStatus;             // 11852
    int m_iStartCount;         // 11856
};

typedef struct CGEN_Node CGEN_Node;
typedef struct CGEN_Link CGEN_Link;
typedef struct CGEN_Graph CGEN_Graph;
typedef struct CGEN_Path CGEN_Path;
typedef struct tVKY_CollisionInfo tVKY_CollisionInfo;
typedef struct VKY_CollisionInfo VKY_CollisionInfo;
typedef struct tVKY_RayInfo tVKY_RayInfo;
typedef struct VKY_RayInfo VKY_RayInfo;
typedef struct BIO BIO;
typedef struct RSA RSA;
typedef struct CRcvPkt CRcvPkt;
typedef struct CSndPkt CSndPkt;
typedef struct CPacketMgr CPacketMgr;
typedef struct CNetworkMgr CNetworkMgr;
typedef struct CClientMgr CClientMgr;
typedef struct CServerMgr CServerMgr;
typedef struct CZoneMgr CZoneMgr;
typedef struct CWorldMgr CWorldMgr;
typedef struct CGameMgr CGameMgr;
typedef struct CObjectMgr CObjectMgr;
typedef struct CEntityMgr CEntityMgr;
typedef struct CActorMgr CActorMgr;
typedef struct CPlayerMgr CPlayerMgr;
typedef struct CNPCMgr CNPCMgr;
typedef struct CMonsterMgr CMonsterMgr;
typedef struct CItemMgr CItemMgr;
typedef struct CSkillMgr CSkillMgr;
typedef struct CQuestMgr CQuestMgr;
typedef struct CDialogMgr CDialogMgr;
typedef struct CScriptMgr CScriptMgr;
typedef struct CLuaMgr CLuaMgr;
typedef struct CEventMgr_t CEventMgr_t;
typedef struct CTimerMgr_t CTimerMgr_t;
typedef struct CTaskMgr_t CTaskMgr_t;
typedef struct CTaskMgr CTaskMgr;
typedef struct CJobMgr CJobMgr;
typedef struct CPoolMgr CPoolMgr;
typedef struct CEventMgr CEventMgr;
typedef struct CTimerMgr CTimerMgr;
typedef struct ScriptData ScriptData;
typedef struct _ScriptData _ScriptData;
typedef struct CJobMgr_t CJobMgr_t;
typedef struct CPoolMgr_t CPoolMgr_t;
typedef struct CMemPool CMemPool;
typedef struct CMemCache CMemCache;
typedef struct CMemBlock CMemBlock;
typedef struct CMemChunk CMemChunk;
typedef struct CMemSlot CMemSlot;
typedef struct CMemHandle CMemHandle;
typedef struct CMemRef CMemRef;
typedef struct CMemPtr CMemPtr;
typedef struct CMemData CMemData;
typedef struct CMemInfo CMemInfo;
typedef struct CMemStat CMemStat;
typedef struct CMemConfig CMemConfig;
typedef struct CMemContext CMemContext;
typedef struct CMemAllocator CMemAllocator;
typedef struct CMemManager CMemManager;
typedef struct CMemSystem CMemSystem;
typedef struct CMemHeap CMemHeap;
typedef struct CMemStack CMemStack;
typedef struct CMemQueue CMemQueue;
typedef struct CMemList CMemList;
typedef struct CMemMap CMemMap;
typedef struct CMemSet CMemSet;
typedef struct CMemTree CMemTree;
typedef struct CMemHash CMemHash;
typedef struct CMemArray CMemArray;
typedef struct CMemVector CMemVector;
typedef struct CMemString CMemString;
typedef struct CMemBuffer CMemBuffer;
typedef struct CMemStream CMemStream;
typedef struct CMemFile CMemFile;
typedef struct CMemSocket CMemSocket;
typedef struct CMemPipe CMemPipe;
typedef struct CMemShared CMemShared;
typedef struct CMemMapped CMemMapped;
typedef struct CMemLocked CMemLocked;
typedef struct CMemProtected CMemProtected;
typedef struct CMemSecure CMemSecure;
typedef struct CMemEncrypted CMemEncrypted;
typedef struct CMemCompressed CMemCompressed;
typedef struct CMemCached CMemCached;
typedef struct CMemPooled CMemPooled;
typedef struct CMemPaged CMemPaged;
typedef struct CMemSegmented CMemSegmented;
typedef struct CMemFragmented CMemFragmented;
typedef struct CMemContiguous CMemContiguous;
typedef struct CMemAligned CMemAligned;
typedef struct CMemPadded CMemPadded;
typedef struct CMemPacked CMemPacked;
typedef struct CMemSparse CMemSparse;
typedef struct CMemDense CMemDense;
typedef struct CMemFixed CMemFixed;
typedef struct CMemVariable CMemVariable;
typedef struct CMemDynamic CMemDynamic;
typedef struct CMemStatic CMemStatic;
typedef struct CMemTemporary CMemTemporary;
typedef struct CMemPermanent CMemPermanent;
typedef struct CMemVolatile CMemVolatile;
typedef struct CMemPersistent CMemPersistent;
typedef struct CMemTransient CMemTransient;
typedef struct CMemResident CMemResident;
typedef struct CMemSwappable CMemSwappable;
typedef struct CMemPageable CMemPageable;
typedef struct CMemLockable CMemLockable;
typedef struct CMemUnlockable CMemUnlockable;
typedef struct CMemReadable CMemReadable;
typedef struct CMemWritable CMemWritable;
typedef struct CMemExecutable CMemExecutable;
typedef struct CMemAccessible CMemAccessible;
typedef struct CMemInaccessible CMemInaccessible;
typedef struct CMemValid CMemValid;
typedef struct CMemInvalid CMemInvalid;
typedef struct CMemNull CMemNull;
typedef struct CMemEmpty CMemEmpty;
typedef struct CMemFull CMemFull;
typedef struct CMemPartial CMemPartial;
typedef struct CMemComplete CMemComplete;
typedef struct CMemIncomplete CMemIncomplete;
typedef struct CMemCorrupt CMemCorrupt;
typedef struct CMemClean CMemClean;
typedef struct CMemDirty CMemDirty;
typedef struct CMemFresh CMemFresh;
typedef struct CMemStale CMemStale;
typedef struct CMemNew CMemNew;
typedef struct CMemOld CMemOld;
typedef struct CMemYoung CMemYoung;
typedef struct CMemAged CMemAged;
typedef struct CMemActive CMemActive;
typedef struct CMemInactive CMemInactive;
typedef struct CMemBusy CMemBusy;
typedef struct CMemIdle CMemIdle;
typedef struct CMemFree CMemFree;
typedef struct CMemUsed CMemUsed;
typedef struct CMemAvailable CMemAvailable;
typedef struct CMemUnavailable CMemUnavailable;
typedef struct CMemReserved CMemReserved;
typedef struct CMemCommitted CMemCommitted;
typedef struct CMemUncommitted CMemUncommitted;
typedef struct CMemAllocated CMemAllocated;
typedef struct CMemDeallocated CMemDeallocated;
typedef struct CMemReleased CMemReleased;
typedef struct CMemRetained CMemRetained;
typedef struct CMemReclaimed CMemReclaimed;
typedef struct CMemRecycled CMemRecycled;
typedef struct CMemReused CMemReused;
typedef struct CMemShared2 CMemShared2;
typedef struct CMemPrivate CMemPrivate;
typedef struct CMemPublic CMemPublic;
typedef struct CMemGlobal CMemGlobal;
typedef struct CMemLocal CMemLocal;
typedef struct CMemRemote CMemRemote;
typedef struct CMemDistributed CMemDistributed;
typedef struct CMemCentralized CMemCentralized;
typedef struct CMemDecentralized CMemDecentralized;
typedef struct CMemHierarchical CMemHierarchical;
typedef struct CMemFlat CMemFlat;
typedef struct CMemLayered CMemLayered;
typedef struct CMemNested CMemNested;
typedef struct CMemRecursive CMemRecursive;
typedef struct CMemIterative CMemIterative;
typedef struct CMemSequential CMemSequential;
typedef struct CMemRandom CMemRandom;
typedef struct CMemOrdered CMemOrdered;
typedef struct CMemUnordered CMemUnordered;
typedef struct CMemSorted CMemSorted;
typedef struct CMemUnsorted CMemUnsorted;
typedef struct CMemIndexed CMemIndexed;
typedef struct CMemUnindexed CMemUnindexed;
typedef struct CMemKeyed CMemKeyed;
typedef struct CMemUnkeyed CMemUnkeyed;
typedef struct CMemNamed CMemNamed;
typedef struct CMemUnnamed CMemUnnamed;
typedef struct CMemTagged CMemTagged;
typedef struct CMemUntagged CMemUntagged;
typedef struct CMemLabeled CMemLabeled;
typedef struct CMemUnlabeled CMemUnlabeled;
typedef struct CMemTyped CMemTyped;
typedef struct CMemUntyped CMemUntyped;
typedef struct CMemSized CMemSized;
typedef struct CMemUnsized CMemUnsized;
typedef struct CMemBounded CMemBounded;
typedef struct CMemUnbounded CMemUnbounded;
typedef struct CMemLimited CMemLimited;
typedef struct CMemUnlimited CMemUnlimited;
typedef struct CMemCapped CMemCapped;
typedef struct CMemUncapped CMemUncapped;
typedef struct CMemQuota CMemQuota;
typedef struct CMemNoQuota CMemNoQuota;
typedef struct CMemThrottled CMemThrottled;
typedef struct CMemUnthrottled CMemUnthrottled;
typedef struct CMemRateLimited CMemRateLimited;
typedef struct CMemUnrateLimited CMemUnrateLimited;
typedef struct CMemPrioritized CMemPrioritized;
typedef struct CMemUnprioritized CMemUnprioritized;
typedef struct CMemScheduled CMemScheduled;
typedef struct CMemUnscheduled CMemUnscheduled;
typedef struct CMemQueued CMemQueued;
typedef struct CMemUnqueued CMemUnqueued;
typedef struct CMemBuffered CMemBuffered;
typedef struct CMemUnbuffered CMemUnbuffered;
typedef struct CMemCached2 CMemCached2;
typedef struct CMemUncached CMemUncached;
typedef struct CMemPrefetched CMemPrefetched;
typedef struct CMemUnprefetched CMemUnprefetched;
typedef struct CMemPreloaded CMemPreloaded;
typedef struct CMemUnpreloaded CMemUnpreloaded;
typedef struct CMemLazyLoaded CMemLazyLoaded;
typedef struct CMemEagerLoaded CMemEagerLoaded;
typedef struct CMemOnDemand CMemOnDemand;
typedef struct CMemPreallocated CMemPreallocated;
typedef struct CMemPostallocated CMemPostallocated;
typedef struct CMemJustInTime CMemJustInTime;
typedef struct CMemAheadOfTime CMemAheadOfTime;
typedef struct CMemRealTime CMemRealTime;
typedef struct CMemNonRealTime CMemNonRealTime;
typedef struct CMemSynchronous CMemSynchronous;
typedef struct CMemAsynchronous CMemAsynchronous;
typedef struct CMemBlocking CMemBlocking;
typedef struct CMemNonBlocking CMemNonBlocking;
typedef struct CMemWaiting CMemWaiting;
typedef struct CMemNonWaiting CMemNonWaiting;
typedef struct CMemPolling CMemPolling;
typedef struct CMemNonPolling CMemNonPolling;
typedef struct CMemInterrupt CMemInterrupt;
typedef struct CMemNonInterrupt CMemNonInterrupt;
typedef struct CMemSignal CMemSignal;
typedef struct CMemNonSignal CMemNonSignal;
typedef struct CMemEvent CMemEvent;
typedef struct CMemNonEvent CMemNonEvent;
typedef struct CMemCallback CMemCallback;
typedef struct CMemNonCallback CMemNonCallback;
typedef struct CMemHook CMemHook;
typedef struct CMemNonHook CMemNonHook;
typedef struct CMemHandler CMemHandler;
typedef struct CMemNonHandler CMemNonHandler;
typedef struct CMemListener CMemListener;
typedef struct CMemNonListener CMemNonListener;
typedef struct CMemObserver CMemObserver;
typedef struct CMemNonObserver CMemNonObserver;
typedef struct CMemSubscriber CMemSubscriber;
typedef struct CMemNonSubscriber CMemNonSubscriber;
typedef struct CMemPublisher CMemPublisher;
typedef struct CMemNonPublisher CMemNonPublisher;
typedef struct CMemProducer CMemProducer;
typedef struct CMemNonProducer CMemNonProducer;
typedef struct CMemConsumer CMemConsumer;
typedef struct CMemNonConsumer CMemNonConsumer;
typedef struct CMemReader CMemReader;
typedef struct CMemNonReader CMemNonReader;
typedef struct CMemWriter CMemWriter;
typedef struct CMemNonWriter CMemNonWriter;
typedef struct CMemSender CMemSender;
typedef struct CMemNonSender CMemNonSender;
typedef struct CMemReceiver CMemReceiver;
typedef struct CMemNonReceiver CMemNonReceiver;
typedef struct CMemSource CMemSource;
typedef struct CMemNonSource CMemNonSource;
typedef struct CMemSink CMemSink;
typedef struct CMemNonSink CMemNonSink;
typedef struct CMemInput CMemInput;
typedef struct CMemNonInput CMemNonInput;
typedef struct CMemOutput CMemOutput;
typedef struct CMemNonOutput CMemNonOutput;
typedef struct CMemBidirectional CMemBidirectional;
typedef struct CMemUnidirectional CMemUnidirectional;
typedef struct CMemDuplex CMemDuplex;
typedef struct CMemSimplex CMemSimplex;
typedef struct CMemHalfDuplex CMemHalfDuplex;
typedef struct CMemFullDuplex CMemFullDuplex;

#define JUMPOUT(x) do {} while(0)


/* Fehlende Typen - Phase 27 */
typedef struct CWayPoints CWayPoints;
typedef struct TargetInfo TargetInfo;
typedef struct NPCGroupInfo NPCGroupInfo;
typedef struct NPCInfo NPCInfo;
typedef struct NPCPool NPCPool;
typedef struct CVKY_CollisionList CVKY_CollisionList;
typedef struct CSceneSharedData CSceneSharedData;
typedef struct CRC32 CRC32;
typedef struct VKY_SCENE_tPoint VKY_SCENE_tPoint;
typedef struct VKY_SCENE_tObjectHandle VKY_SCENE_tObjectHandle;
typedef struct CVKY_MeshFaceCache CVKY_MeshFaceCache;
typedef struct CVKY_CollisionCache CVKY_CollisionCache;
typedef struct CVKY_EntityManager CVKY_EntityManager;
typedef struct CVKY_Entity CVKY_Entity;
typedef struct CGEN_NiceNodeLinkList CGEN_NiceNodeLinkList;
typedef struct CVector4 CVector4;
typedef struct tf18CVKY_EntityManager tf18CVKY_EntityManager;


/* Fehlende Typen - Phase 28 */
typedef struct CVKY_NPCTypeList CVKY_NPCTypeList;
typedef struct CVKY_PCList CVKY_PCList;

#endif

/* Fehlende Typen - Phase 49 */
typedef struct CVKY_CollisionResponse CVKY_CollisionResponse;
typedef struct CVKY_Brush CVKY_Brush;

// Typ-Aliase für IDA-Dekompilierung
// tMemCacheObject und CMemObject sind wahrscheinlich gleich
#define tMemCacheObject CMemObject


// Weitere fehlende Typen
struct stLoc;
struct VKY_SCENE_tBoundingBox;
struct VKY_SCENE_tObjectHandle;
struct VKY_SCENE_tPoint;

