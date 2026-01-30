// Stub implementations for zoneserver
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

typedef unsigned int DWORD;
typedef unsigned char BYTE;
typedef unsigned short WORD;

struct CDBAccess;
struct CCommsMgr;
struct CSceneMgr;
struct CEventMgr;
struct CSession;
// MySQL Typen
struct MYSQL;
struct MYSQL_RES;
typedef char** MYSQL_ROW;


#define CDBACCESS_SIZE 0x2001364
#define CCOMMS_SIZE 0x118

struct CProcMgr {
    void* pProcList;
    void* pProcTail;
    int iCurrPID;
    void* pLog;
    int ipipe_fd;
    void* m_pCommsMgr;
    void* m_pSceneMgr;
    void* m_pEventMgr;
    void* m_pMemMgr;
    void* m_pTaskMgr;
    void* m_pAI;
    char m_ProcCmdsMem[20];
    int m_iMemID;
    int iStatus;
    int m_iReady;
    char ZoneInfo[264];
    void* m_pDBAccess;
    char db_mutex[24];
    int fExit;
    char SysProcCtrlBlk[11480];
    int m_iStatus;
    int m_iStartCount;
};

// Externe Funktionen
extern "C" {
    void _Z14CDBAccess_ctorP9CDBAccess(CDBAccess *self);
    int _Z14CDBAccess_InitP9CDBAccessPcS1_S1_S1_(CDBAccess *self, char *db, char *host, char *user, char *pass);
    int _Z18CDBAccess_SQLQueryP9CDBAccessPcz(CDBAccess *self, const char *format, ...);
    int _Z22CDBAccess_FetchNextRowP9CDBAccessPcz(CDBAccess *self, const char *format, ...);
    void _Z14CCommsMgr_ctorP9CCommsMgr(CCommsMgr *self);
    void _Z14CEventMgr_ctorP9CEventMgr(CEventMgr *self);
}

// Fehlende Stubs
extern "C" {
    int luaK_jump() { return 0; }
    void ERR_print_errors_fp(void* fp) { }
}

// CDBAccess_FetchNextRow Stub - wird vom dekompilierten Code aufgerufen
int CDBAccess_FetchNextRow(CDBAccess* self, char* fmt, ...) {
    return -1;
}

// Globale Variablen
char ProcMgr[12000];
int daemon_flag = 0;
int g_sqrttable = 0;

char cfg_DBName[65] = "fwonline";
char cfg_DBHost[65] = "localhost";
char cfg_DBUser[17] = "root";
char cfg_DBPass[17] = "";
char cfg_WorldServer[65] = "127.0.0.1";
int cfg_PortNumber = 9999;
int cfg_WPortNumber = 8888;
int cfg_ServerID = 1;
int cfg_NumConns = 600;
int cfg_NumThreads = 8;
int cfg_MaxNPC = 1000;
int cfg_MaxSpawnPt = 30000;
char cfg_SceneDir[256] = "/FWO/Zoneserver/Scenes/";
char cfg_DBScriptPath[256] = "/FWO/Zoneserver/DBScripts/";

void print_msg(const char* msg) { write(1, msg, strlen(msg)); }

void print_int(int val) {
    char buf[32]; int len = 0;
    int tmp = val < 0 ? -val : val;
    if (val < 0) buf[len++] = '-';
    if (tmp == 0) buf[len++] = '0';
    else {
        char digits[16]; int dlen = 0;
        while (tmp > 0) { digits[dlen++] = '0' + (tmp % 10); tmp /= 10; }
        while (dlen > 0) buf[len++] = digits[--dlen];
    }
    write(1, buf, len);
}

void print_hex(unsigned char* data, int len) {
    char hex[] = "0123456789ABCDEF";
    for (int i = 0; i < len; i++) {
        char buf[4];
        buf[0] = hex[(data[i] >> 4) & 0xF];
        buf[1] = hex[data[i] & 0xF];
        buf[2] = ' ';
        write(1, buf, 3);
    }
}

int LoadConfig_safe(const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) return -1;
    char buf[8192];
    int n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return -1;
    buf[n] = 0;
    
    char* line = buf;
    while (line && *line) {
        char* next = strchr(line, '\n');
        if (next) *next++ = 0;
        while (*line == ' ' || *line == '\t') line++;
        if (*line == ';' || *line == '#' || *line == 0) { line = next; continue; }
        
        char key[64] = {0}, value[256] = {0};
        int i = 0;
        while (*line && *line != ' ' && *line != '\t' && i < 63) key[i++] = *line++;
        key[i] = 0;
        while (*line == ' ' || *line == '\t') line++;
        i = 0;
        while (*line && *line != '\n' && *line != '\r' && i < 255) value[i++] = *line++;
        value[i] = 0;
        i = strlen(value) - 1;
        while (i >= 0 && (value[i] == ' ' || value[i] == '\t' || value[i] == '\r')) value[i--] = 0;
        
        if (strcmp(key, "DBName") == 0) strncpy(cfg_DBName, value, 64);
        else if (strcmp(key, "DBHost") == 0) strncpy(cfg_DBHost, value, 64);
        else if (strcmp(key, "DBUser") == 0) strncpy(cfg_DBUser, value, 16);
        else if (strcmp(key, "DBPassword") == 0) strncpy(cfg_DBPass, value, 16);
        else if (strcmp(key, "WorldServer") == 0) strncpy(cfg_WorldServer, value, 64);
        else if (strcmp(key, "xPortNumber") == 0) cfg_PortNumber = atoi(value);
        else if (strcmp(key, "WPortNumber") == 0) cfg_WPortNumber = atoi(value);
        else if (strcmp(key, "ServerID") == 0) cfg_ServerID = atoi(value);
        else if (strcmp(key, "NumConns") == 0) cfg_NumConns = atoi(value);
        else if (strcmp(key, "NumThreads") == 0) cfg_NumThreads = atoi(value);
        else if (strcmp(key, "MaxNPC") == 0) cfg_MaxNPC = atoi(value);
        else if (strcmp(key, "MaxSpawnPt") == 0) cfg_MaxSpawnPt = atoi(value);
        else if (strcmp(key, "SceneDir1") == 0) strncpy(cfg_SceneDir, value, 255);
        else if (strcmp(key, "DBScriptPath") == 0) strncpy(cfg_DBScriptPath, value, 255);
        line = next;
    }
    return 0;
}

void PrintConfig() {
    print_msg("Configuration:\n");
    print_msg("  DBName:      "); print_msg(cfg_DBName); print_msg("\n");
    print_msg("  DBHost:      "); print_msg(cfg_DBHost); print_msg("\n");
    print_msg("  DBUser:      "); print_msg(cfg_DBUser); print_msg("\n");
    print_msg("  DBPass:      '"); print_msg(cfg_DBPass); print_msg("'\n");
    print_msg("  WorldServer: "); print_msg(cfg_WorldServer); print_msg(":"); 
    print_int(cfg_WPortNumber); print_msg("\n");
    print_msg("  ServerID:    "); print_int(cfg_ServerID); print_msg("\n");
    print_msg("  PortNumber:  "); print_int(cfg_PortNumber); print_msg("\n");
}

int g_worldsock = -1;
int g_udp_sock = -1;
int g_game_sock = -1;  // Socket fuer Port 40000 (Spielkommunikation)
#define GAME_PORT 40000
CDBAccess* g_pDBAccess = NULL;
pthread_mutex_t g_db_mutex = PTHREAD_MUTEX_INITIALIZER;

int CreateUDPSocket(int port) {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) return -1;
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    print_msg("[Network] UDP socket bound to port "); print_int(port); print_msg("\n");
    return sock;
}

int ConnectToWorldServer() {
    print_msg("[Network] Connecting to WorldServer at ");
    print_msg(cfg_WorldServer); print_msg(":"); print_int(cfg_WPortNumber); print_msg("...\n");
    g_worldsock = socket(AF_INET, SOCK_STREAM, 0);
    if (g_worldsock < 0) return -1;
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(cfg_WPortNumber);
    addr.sin_addr.s_addr = inet_addr(cfg_WorldServer);
    if (connect(g_worldsock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(g_worldsock);
        g_worldsock = -1;
        return -1;
    }
    print_msg("[Network] Connected to WorldServer!\n");
    return 0;
}

// Externe MySQL Funktionen
extern MYSQL_RES* mysql_store_result(MYSQL* mysql);
extern MYSQL_ROW mysql_fetch_row(MYSQL_RES* result);
extern void mysql_free_result(MYSQL_RES* result);
extern int mysql_query(MYSQL* mysql, const char* query, unsigned int len);

int CCommsMgr_Authenticate(CCommsMgr* self, const char* ticket, unsigned int* out_charid) {
    if (!g_pDBAccess || !ticket || !out_charid) return -1;
    
    // Baue die Query
    char query[256];
    int qlen = snprintf(query, sizeof(query), 
        "select CharID,Username from authenticated where Ticket='%s'", ticket);
    
    print_msg("  [AUTH] Query: "); print_msg(query); print_msg("\n");
    
    pthread_mutex_lock(&g_db_mutex);
    
    // Fuehre Query aus - g_pDBAccess ist auch die MYSQL-Struktur (am Anfang)
    MYSQL* mysql = (MYSQL*)g_pDBAccess;
    int ret = mysql_query(mysql, query, qlen);
    print_msg("  [AUTH] mysql_query returned: "); print_int(ret); print_msg("\n");
    
    if (ret != 0) {
        pthread_mutex_unlock(&g_db_mutex);
        return -1;
    }
    
    // Hole das Ergebnis
    MYSQL_RES* result = mysql_store_result(mysql);
    if (!result) {
        print_msg("  [AUTH] mysql_store_result returned NULL\n");
        pthread_mutex_unlock(&g_db_mutex);
        return -1;
    }
    
    // Hole die erste Zeile
    MYSQL_ROW row = mysql_fetch_row(result);
    if (!row) {
        print_msg("  [AUTH] No rows found\n");
        mysql_free_result(result);
        pthread_mutex_unlock(&g_db_mutex);
        return -1;
    }
    
    // Extrahiere CharID und Username
    if (row[0]) {
        *out_charid = atoi(row[0]);
    }
    char username[64] = {0};
    if (row[1]) {
        strncpy(username, row[1], 63);
    }
    
    mysql_free_result(result);
    pthread_mutex_unlock(&g_db_mutex);
    
    print_msg("  [AUTH] SUCCESS! CharID="); print_int(*out_charid);
    print_msg(" Username='"); print_msg(username); print_msg("'\n");
    return 0;
}

// Session-Struktur (vereinfacht)
#define CSESSION_SIZE 0x338
static char g_Session[CSESSION_SIZE];
static int g_SessionInitialized = 0;

// Connection-Verwaltung
#define MAX_CONNECTIONS 100
struct ClientConnection {
    int sock;
    unsigned int charid;
    struct sockaddr_in addr;
    int active;
};
static struct ClientConnection g_Connections[MAX_CONNECTIONS];
static int g_ConnectionCount = 0;

// Einfache Session-Initialisierung
CSession* CCommsMgr_SelectSession(CCommsMgr* self, struct sockaddr_in* addr, unsigned int charid) {
    if (!g_SessionInitialized) {
        memset(g_Session, 0, CSESSION_SIZE);
        // Setze max connections (offset 0x21C)
        *((int*)(g_Session + 0x21C)) = 100;
        // Setze current connections (offset 0x2EC)
        *((int*)(g_Session + 0x2EC)) = 0;
        g_SessionInitialized = 1;
        print_msg("  [SESSION] Initialized new session\n");
    }
    return (CSession*)g_Session;
}

// Einfache AddConnection - sendet Antwort an Client
int CSession_AddConnection(CSession* self, struct sockaddr_in* addr, unsigned int charid, int sock, char* ticket, void* taskmgr) {
    char* session = (char*)self;
    int current = *((int*)(session + 0x2EC));
    int max = *((int*)(session + 0x21C));
    
    print_msg("  [SESSION] AddConnection: CharID="); print_int(charid);
    print_msg(" Current="); print_int(current);
    print_msg(" Max="); print_int(max); print_msg("\n");
    
    if (current >= max) {
        // Session voll - sende Fehler
        unsigned char response[4] = {0x07, 0x00, 0x00, 0x00};
        sendto(sock, response, 4, 0, (struct sockaddr*)addr, sizeof(struct sockaddr_in));
        print_msg("  [SESSION] FULL - sent error response\n");
        return -1;
    }
    
    // Erhoehe Connection-Zaehler
    *((int*)(session + 0x2EC)) = current + 1;
    
    // Sende Erfolgs-Antwort
    // Original-Format: Typ 0x06 + 2 Bytes Port-Nummer
    // Das Paket wird mit CSndPkt aufgebaut:
    // [Laenge:4][Typ:1][Flags:1][Seq:1][Reserved:1][Daten...]
    // Fuer Typ 0x06: Daten = Port (2 Bytes)
    
    // Verwende Port 40000 fuer Spielkommunikation (wie das Original!)
    // Das Original sendet Port 40000 in der Auth-Response
    unsigned short client_port = GAME_PORT;  // Port 40000

    print_msg("  [SESSION] Using game port "); print_int(client_port); print_msg(" for client\n");
    
    // Baue das Antwort-Paket
    // Format: [Typ:1][Flags:1][Seq:1][Reserved:1][Port:2] = 6 Bytes
    // OHNE die 4-Byte Laenge am Anfang!
    unsigned char response[6];
    response[0] = 0x06;  // Typ: Connect Response
    response[1] = 0x00;  // Flags
    response[2] = 0x01;  // Sequence
    response[3] = 0x00;  // Reserved
    response[4] = (client_port >> 0) & 0xFF;  // Port Low
    response[5] = (client_port >> 8) & 0xFF;  // Port High
    
    print_msg("  [SESSION] Sending response: ");
    print_hex(response, 6);
    print_msg("\n");
    
    int sent = sendto(sock, response, 6, 0, (struct sockaddr*)addr, sizeof(struct sockaddr_in));
    print_msg("  [SESSION] Sent auth response ("); print_int(sent); print_msg(" bytes)\n");
    
    // Speichere die Client-Adresse in Connection-Array (nutze Game-Socket Port 40000)
    if (g_ConnectionCount < MAX_CONNECTIONS) {
        g_Connections[g_ConnectionCount].sock = g_game_sock;  // Game-Socket Port 40000
        g_Connections[g_ConnectionCount].charid = charid;
        memcpy(&g_Connections[g_ConnectionCount].addr, addr, sizeof(struct sockaddr_in));
        g_Connections[g_ConnectionCount].active = 1;
        g_ConnectionCount++;
        print_msg("  [SESSION] Connection stored on game port (total: "); print_int(g_ConnectionCount); print_msg(")\n");
    } else {
        print_msg("  [SESSION] ERROR: Max connections reached\n");
        return -1;
    }
    
    return 0;
}

// Verarbeite Pakete von allen Client-Connections
static int g_DebugCounter = 0;

void ProcessClientConnections() {
    // Debug IMMER bei jedem 60. Aufruf (ca. 1x pro Minute)
    if (g_DebugCounter % 10 == 0) {
        print_msg("[DEBUG] ProcessClientConnections called, connections="); print_int(g_ConnectionCount); print_msg("\n");
    }
    g_DebugCounter++;

    // Empfange direkt vom Game-Socket (Port 40000)
    if (g_game_sock < 0) return;

    // Zeige Socket-Info einmalig
    static int shown_socket_info = 0;
    if (!shown_socket_info && g_ConnectionCount > 0) {
        struct sockaddr_in local_addr;
        socklen_t local_len = sizeof(local_addr);
        getsockname(g_game_sock, (struct sockaddr*)&local_addr, &local_len);
        print_msg("[DEBUG] Game socket "); print_int(g_game_sock);
        print_msg(" bound to port "); print_int(ntohs(local_addr.sin_port)); print_msg("\n");
        shown_socket_info = 1;
    }

    char buffer[0x600];
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);

    // Non-blocking receive vom Game-Socket (Port 40000)
    int n = recvfrom(g_game_sock, buffer, sizeof(buffer), MSG_DONTWAIT, (struct sockaddr*)&from_addr, &from_len);

    // Finde die passende Connection basierend auf der Absender-Adresse
    int i = -1;
    if (n > 0) {
        for (int j = 0; j < g_ConnectionCount; j++) {
            if (g_Connections[j].active &&
                g_Connections[j].addr.sin_addr.s_addr == from_addr.sin_addr.s_addr) {
                i = j;
                break;
            }
        }
        if (i < 0 && g_ConnectionCount > 0) {
            // Neue Verbindung von bekanntem Client (Port kann sich aendern)
            i = 0;  // Verwende erste Connection
        }
    }

    if (n > 0 && i >= 0) {
        // Paket-Format: [MsgID:1][UID:1][Flags:1][SData:1][Data...]
        unsigned char msg_id = buffer[0];
        unsigned char uid = buffer[1];
        unsigned char flags = buffer[2];

        print_msg("[Client "); print_int(i); print_msg("] PKT 0x");
        char hex[3];
        hex[0] = "0123456789ABCDEF"[(msg_id >> 4) & 0xF];
        hex[1] = "0123456789ABCDEF"[msg_id & 0xF];
        hex[2] = 0;
        print_msg(hex);
        print_msg(" UID="); print_int(uid);
        print_msg(" Flags="); print_int(flags);
        print_msg(" Len="); print_int(n);
        print_msg("\n");

        // Sende ACK fuer Pakete die eine Antwort erwarten (Flags & 0x01)
        if (flags & 0x01) {
            // Original ACK-Format aus AddAckPkt__7CSndPkt:
            // MsgID=0x14, UID=0x00, Flags=0x01, dann Liste der UIDs
            unsigned char ack[5];
            ack[0] = 0x14;  // ACK Paket-Typ (fest!)
            ack[1] = 0x00;  // UID = 0
            ack[2] = 0x01;  // Flags = 0x01 (nicht 0x02!)
            ack[3] = 0x00;  // SData
            ack[4] = uid;   // UID des bestaetigten Pakets
            sendto(g_game_sock, ack, 5, 0, (struct sockaddr*)&from_addr, sizeof(struct sockaddr_in));
            print_msg("  -> ACK sent (0x14 format)\n");
        }

        // Spezielle Behandlung fuer Paket 0x15 (Sync Request)
        if (msg_id == 0x15 && n >= 12) {
            unsigned int pkt_charid = *((unsigned int*)(buffer + 8));
            print_msg("  -> Sync Request for CharID="); print_int(pkt_charid); print_msg("\n");

            // Markiere dass wir Sync-Pakete senden sollen
            g_Connections[i].active = 2;  // 2 = syncing
        }
    }
}

// Sende 0x14 Position-Update Pakete (wie das Original)
static unsigned int g_packet_counter = 0;

void SendPositionUpdates() {
    if (g_game_sock < 0 || g_ConnectionCount == 0) return;

    for (int i = 0; i < g_ConnectionCount; i++) {
        if (g_Connections[i].active < 1) continue;

        // Baue 0x14 Paket im Original-Format (198 Bytes)
        // Format aus tcpdump:
        // 14 00 01 00 02 03 00 00 00 00 00 00 00 00
        // 14 00 20 40 [counter:4] [x:4] [y:4] [z:4] [facing:2] [flags:2]
        // [NPC data: 8x 20 bytes each]

        unsigned char pkt[200];
        memset(pkt, 0, 200);

        // Header
        pkt[0] = 0x14;  // MsgID
        pkt[1] = 0x00;  // UID
        pkt[2] = 0x01;  // Flags
        pkt[3] = 0x00;  // SData
        pkt[4] = 0x02;  // ?
        pkt[5] = 0x03;  // ?
        // Bytes 6-13 = 0

        // Sub-Header
        pkt[14] = 0x14;  // Sub-MsgID
        pkt[15] = 0x00;
        pkt[16] = 0x20;  // ?
        pkt[17] = 0x40;  // ?

        // Counter (incrementing)
        g_packet_counter++;
        pkt[18] = (g_packet_counter >> 0) & 0xFF;
        pkt[19] = (g_packet_counter >> 8) & 0xFF;
        pkt[20] = 0x00;
        pkt[21] = 0x00;

        // Position aus Datenbank: x=-9358.89, y=237.65, z=17831.71
        // Als float: 0xC6120ECA, 0x436DD8F0, 0x468B4C92
        // Aber das Original zeigt: 0e ca 12 c6, f0 d8 65 43, 92 fc 89 46
        float pos_x = -9358.89f;
        float pos_y = 237.65f;
        float pos_z = 17831.71f;
        memcpy(&pkt[22], &pos_x, 4);
        memcpy(&pkt[26], &pos_y, 4);
        memcpy(&pkt[30], &pos_z, 4);

        // Facing + Flags (aus Original: 66 00 c6 f7)
        pkt[34] = 0x66;
        pkt[35] = 0x00;
        pkt[36] = 0xc6;
        pkt[37] = 0xf7;

        // NPC Data (8 NPCs, je 20 Bytes) - kopiere aus Original
        // NPC 1: 10 00 21 40 88 2c 00 10 a6 fd 6c 00 36 09 3a 00 00 d2 d5 a7
        unsigned char npc_data[] = {
            0x10, 0x00, 0x21, 0x40, 0x88, 0x2c, 0x00, 0x10, 0xa6, 0xfd, 0x6c, 0x00, 0x36, 0x09, 0x3a, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x8d, 0x2c, 0x00, 0x10, 0xca, 0x06, 0x4d, 0x00, 0x87, 0x08, 0xa8, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x89, 0x2c, 0x00, 0x10, 0xac, 0xfa, 0xf1, 0xff, 0xc3, 0x06, 0x5f, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x8e, 0x2c, 0x00, 0x10, 0x67, 0x04, 0x41, 0x00, 0x27, 0x06, 0x01, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x8a, 0x2c, 0x00, 0x10, 0x8d, 0xff, 0x29, 0x00, 0x56, 0x03, 0x69, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x8b, 0x2c, 0x00, 0x10, 0xd6, 0xfc, 0x32, 0x00, 0x72, 0x03, 0x57, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x8f, 0x2c, 0x00, 0x10, 0xc1, 0x02, 0x1f, 0x00, 0x74, 0x02, 0x6b, 0x00, 0x00, 0xd2, 0xd5, 0xa7,
            0x10, 0x00, 0x21, 0x40, 0x8c, 0x2c, 0x00, 0x10, 0x0f, 0x01, 0x18, 0x00, 0x3b, 0x02, 0x06, 0x00, 0x00, 0xd2, 0xd5, 0xa7
        };
        memcpy(&pkt[38], npc_data, 160);

        sendto(g_game_sock, pkt, 198, 0,
               (struct sockaddr*)&g_Connections[i].addr, sizeof(struct sockaddr_in));
    }
}

int CCommsMgr_Process(CCommsMgr *self) {
    
    char* selfptr = (char*)self;
    int sock = *((int*)(selfptr + 0x10C));
    if (sock < 0) return 0;
    
    char buffer[0x600];
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);
    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
    
    int n = recvfrom(sock, buffer, sizeof(buffer), MSG_PEEK, (struct sockaddr*)&from_addr, &from_len);
    if (n > 0) {
        // Nur Auth-Pakete (17 Bytes) hier verarbeiten
        if (n == 17) {
            // Paket aus dem Buffer entfernen
            recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr*)&from_addr, &from_len);
            
            print_msg("[Network] Received "); print_int(n); print_msg(" bytes from ");
            print_msg(inet_ntoa(from_addr.sin_addr)); print_msg(":"); 
            print_int(ntohs(from_addr.sin_port)); print_msg("\n");
            
            char ticket[14];
            memcpy(ticket, buffer + 4, 13);
            ticket[13] = 0;
            print_msg("  [AUTH] Packet Header: ");
            print_hex((unsigned char*)buffer, 4);
            print_msg("\n");
            print_msg("  [AUTH] Ticket: '"); print_msg(ticket); print_msg("'\n");
            unsigned int charid = 0;
            if (CCommsMgr_Authenticate(self, ticket, &charid) == 0) {
                CSession* session = CCommsMgr_SelectSession(self, &from_addr, charid);
                if (session) {
                    CSession_AddConnection(session, &from_addr, charid, sock, ticket, NULL);
                }
            } else {
                print_msg("  [AUTH] FAILED\n");
            }
        }
        // Andere Pakete werden in ProcessClientConnections verarbeitet
    }
    return 0;
}

int CProcMgr_Startup(CProcMgr *self) {
    print_msg("\n[CProcMgr_Startup] Initializing...\n");
    memset(self, 0, sizeof(CProcMgr));
    self->iStatus = 1; self->m_iStatus = 2; self->fExit = 0;
    pthread_mutex_init((pthread_mutex_t*)self->db_mutex, NULL);
    *((unsigned short*)(self->ZoneInfo + 186)) = cfg_ServerID;
    
    print_msg("[CProcMgr_Startup] Allocating CDBAccess (~32MB)...\n");
    self->m_pDBAccess = malloc(CDBACCESS_SIZE);
    if (!self->m_pDBAccess) return -1;
    memset(self->m_pDBAccess, 0, CDBACCESS_SIZE);
    _Z14CDBAccess_ctorP9CDBAccess((CDBAccess*)self->m_pDBAccess);
    g_pDBAccess = (CDBAccess*)self->m_pDBAccess;
    
    print_msg("[CProcMgr_Startup] Connecting to database...\n");
    if (_Z14CDBAccess_InitP9CDBAccessPcS1_S1_S1_((CDBAccess*)self->m_pDBAccess, 
        cfg_DBName, cfg_DBHost, cfg_DBUser, cfg_DBPass) < 0) {
        print_msg("[CProcMgr_Startup] WARNING: DB connection failed!\n");
    } else {
        print_msg("[CProcMgr_Startup] Database connected!\n");
    }
    
    print_msg("[CProcMgr_Startup] Initializing CCommsMgr...\n");
    self->m_pCommsMgr = malloc(CCOMMS_SIZE);
    if (self->m_pCommsMgr) {
        memset(self->m_pCommsMgr, 0, CCOMMS_SIZE);
        _Z14CCommsMgr_ctorP9CCommsMgr((CCommsMgr*)self->m_pCommsMgr);
        *((void**)((char*)self->m_pCommsMgr + 0x00)) = self->m_pDBAccess;
        g_udp_sock = CreateUDPSocket(cfg_PortNumber);
        if (g_udp_sock >= 0) *((int*)((char*)self->m_pCommsMgr + 0x10C)) = g_udp_sock;

        // Erstelle Game-Socket auf Port 40000 (wie das Original!)
        g_game_sock = CreateUDPSocket(GAME_PORT);
        if (g_game_sock < 0) {
            print_msg("[CProcMgr_Startup] WARNING: Could not create game socket on port 40000!\n");
        }
    }
    
    print_msg("[CProcMgr_Startup] Initializing CSceneMgr...\n");
    self->m_pSceneMgr = malloc(0x755c);
    if (self->m_pSceneMgr) memset(self->m_pSceneMgr, 0, 0x755c);
    
    print_msg("[CProcMgr_Startup] Initializing CEventMgr...\n");
    self->m_pEventMgr = malloc(1024);
    if (self->m_pEventMgr) {
        memset(self->m_pEventMgr, 0, 1024);
        _Z14CEventMgr_ctorP9CEventMgr((CEventMgr*)self->m_pEventMgr);
    }
    
    print_msg("[CProcMgr_Startup] Creating command pipe...\n");
    unlink("/tmp/zoneserver.pipe");
    mkfifo("/tmp/zoneserver.pipe", 0666);
    self->ipipe_fd = open("/tmp/zoneserver.pipe", O_RDONLY | O_NONBLOCK);
    
    ConnectToWorldServer();
    print_msg("[CProcMgr_Startup] Complete.\n");
    return 0;
}

int CProcMgr_Process(CProcMgr *self) {
    print_msg("\n[CProcMgr_Process] Main loop started.\n");
    print_msg("Listening on UDP port "); print_int(cfg_PortNumber); print_msg("\n\n");
    self->m_iStatus = 2;
    
    fd_set readfds; struct timeval tv; char cmd_buf[256]; int loop_count = 0;
    int max_fd = self->ipipe_fd > g_udp_sock ? self->ipipe_fd : g_udp_sock;
    
    while (self->fExit == 0) {
        if (loop_count % 60 == 0) { print_msg("[Heartbeat] "); print_int(loop_count); print_msg("s\n"); }
        loop_count++;
        
        FD_ZERO(&readfds);
        if (self->ipipe_fd >= 0) FD_SET(self->ipipe_fd, &readfds);
        if (g_udp_sock >= 0) FD_SET(g_udp_sock, &readfds);
        tv.tv_sec = 1; tv.tv_usec = 0;
        
        int sel_result = select(max_fd + 1, &readfds, NULL, NULL, &tv);
        
        // Verarbeite Client-Connections bei JEDEM Durchlauf (nicht nur bei select > 0)
        ProcessClientConnections();

        // Sende Position-Updates alle 500ms (wie das Original)
        SendPositionUpdates();
        
        if (sel_result > 0) {
            if (self->ipipe_fd >= 0 && FD_ISSET(self->ipipe_fd, &readfds)) {
                int n = read(self->ipipe_fd, cmd_buf, 255);
                if (n > 0) { cmd_buf[n] = 0; if (strcmp(cmd_buf, "exit\n") == 0 || strcmp(cmd_buf, "exit") == 0) self->fExit = 1; }
            }
            if (g_udp_sock >= 0 && FD_ISSET(g_udp_sock, &readfds) && self->m_pCommsMgr) {
                CCommsMgr_Process((CCommsMgr*)self->m_pCommsMgr);
            }
        }
    }
    
    print_msg("\nShutting down...\n");
    if (g_worldsock >= 0) close(g_worldsock);
    if (g_udp_sock >= 0) close(g_udp_sock);
    if (self->ipipe_fd >= 0) close(self->ipipe_fd);
    return 0;
}

int main(int argc, char** argv) {
    print_msg("================================================\n");
    print_msg("  FWOnline Zoneserver - Recompiled\n");
    print_msg("================================================\n");
    signal(SIGPIPE, SIG_IGN);
    print_msg("\nLoading ZS.conf...\n");
    if (LoadConfig_safe("ZS.conf") < 0) print_msg("ZS.conf not found.\n");
    else print_msg("Config loaded.\n");
    PrintConfig();
    if (CProcMgr_Startup((CProcMgr*)&ProcMgr) < 0) { print_msg("Startup failed!\n"); return 1; }
    CProcMgr_Process((CProcMgr*)&ProcMgr);
    print_msg("Shutdown complete.\n");
    return 0;
}






















