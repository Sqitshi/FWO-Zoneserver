// Minimal stub implementations for zoneserver
// main, CProcMgr_Startup, CProcMgr_Process kommen aus dem Original-Binary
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

// Globale Variablen die das Original-Binary erwartet
char ProcMgr[12000];
int daemon_flag = 0;
int g_sqrttable = 0;

// Diese Funktion wird vom dekompilierten Code aufgerufen aber nicht implementiert
int CDBAccess_FetchNextRow(CDBAccess* self, char* fmt, ...) { return 0; }

extern "C" {
    int luaK_jump() { return 0; }
    void ERR_print_errors_fp(void* fp) { }
}
