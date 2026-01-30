// MySQL Wrapper functions - call real libmysqlclient.so.10
#include <dlfcn.h>
#include <stddef.h>
#include <unistd.h>
#include <string.h>

void dbg(const char* msg) { write(1, msg, strlen(msg)); }

void dbg_int(int val) {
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

struct MYSQL;
struct MYSQL_RES;
typedef char** MYSQL_ROW;

typedef void* (*mysql_init_fn)(void*);
typedef void* (*mysql_real_connect_fn)(void*, const char*, const char*, const char*, const char*, unsigned int, const char*, unsigned long);
typedef void* (*mysql_store_result_fn)(void*);
typedef char** (*mysql_fetch_row_fn)(void*);
typedef void (*mysql_free_result_fn)(void*);
typedef void (*mysql_close_fn)(void*);
typedef unsigned long long (*mysql_num_rows_fn)(void*);
typedef unsigned long long (*mysql_affected_rows_fn)(void*);
typedef unsigned long long (*mysql_insert_id_fn)(void*);
typedef unsigned long (*mysql_real_escape_string_fn)(void*, char*, const char*, unsigned long);
typedef int (*mysql_query_fn)(void*, const char*);
typedef unsigned int (*mysql_errno_fn)(void*);
typedef const char* (*mysql_error_fn)(void*);

static void* mysql_lib = NULL;
static int load_attempted = 0;
static mysql_init_fn real_mysql_init = NULL;
static mysql_real_connect_fn real_mysql_real_connect = NULL;
static mysql_store_result_fn real_mysql_store_result = NULL;
static mysql_fetch_row_fn real_mysql_fetch_row = NULL;
static mysql_free_result_fn real_mysql_free_result = NULL;
static mysql_close_fn real_mysql_close = NULL;
static mysql_num_rows_fn real_mysql_num_rows = NULL;
static mysql_affected_rows_fn real_mysql_affected_rows = NULL;
static mysql_insert_id_fn real_mysql_insert_id = NULL;
static mysql_real_escape_string_fn real_mysql_real_escape_string = NULL;
static mysql_query_fn real_mysql_query = NULL;
static mysql_errno_fn real_mysql_errno = NULL;
static mysql_error_fn real_mysql_error = NULL;

static int load_mysql_lib() {
    if (mysql_lib) return 1;
    if (load_attempted) return 0;
    load_attempted = 1;
    
    dbg("  [MySQL] Loading library...\n");
    
    const char* paths[] = {
        "libmysqlclient.so.10",
        "/lib/libmysqlclient.so.10",
        "/usr/lib/libmysqlclient.so.10",
        NULL
    };
    
    for (int i = 0; paths[i]; i++) {
        mysql_lib = dlopen(paths[i], RTLD_NOW | RTLD_GLOBAL);
        if (mysql_lib) {
            dbg("  [MySQL] Loaded: "); dbg(paths[i]); dbg("\n");
            break;
        }
    }
    
    if (!mysql_lib) {
        dbg("  [MySQL] ERROR: Could not load library!\n");
        return 0;
    }
    
    real_mysql_init = (mysql_init_fn)dlsym(mysql_lib, "mysql_init");
    real_mysql_real_connect = (mysql_real_connect_fn)dlsym(mysql_lib, "mysql_real_connect");
    real_mysql_store_result = (mysql_store_result_fn)dlsym(mysql_lib, "mysql_store_result");
    real_mysql_fetch_row = (mysql_fetch_row_fn)dlsym(mysql_lib, "mysql_fetch_row");
    real_mysql_free_result = (mysql_free_result_fn)dlsym(mysql_lib, "mysql_free_result");
    real_mysql_close = (mysql_close_fn)dlsym(mysql_lib, "mysql_close");
    real_mysql_num_rows = (mysql_num_rows_fn)dlsym(mysql_lib, "mysql_num_rows");
    real_mysql_affected_rows = (mysql_affected_rows_fn)dlsym(mysql_lib, "mysql_affected_rows");
    real_mysql_insert_id = (mysql_insert_id_fn)dlsym(mysql_lib, "mysql_insert_id");
    real_mysql_real_escape_string = (mysql_real_escape_string_fn)dlsym(mysql_lib, "mysql_real_escape_string");
    real_mysql_query = (mysql_query_fn)dlsym(mysql_lib, "mysql_query");
    real_mysql_errno = (mysql_errno_fn)dlsym(mysql_lib, "mysql_errno");
    real_mysql_error = (mysql_error_fn)dlsym(mysql_lib, "mysql_error");
    
    dbg("  [MySQL] Symbols loaded OK\n");
    return 1;
}

MYSQL* mysql_init(MYSQL* mysql) {
    dbg("  [MySQL] mysql_init called\n");
    if (!load_mysql_lib() || !real_mysql_init) return NULL;
    MYSQL* r = (MYSQL*)real_mysql_init(mysql);
    dbg("  [MySQL] mysql_init returned: "); dbg(r ? "OK\n" : "NULL\n");
    return r;
}

MYSQL* mysql_real_connect(MYSQL* mysql, const char* host, const char* user, const char* passwd,
    const char* db, unsigned int port, const char* unix_socket, unsigned long client_flag) {
    dbg("  [MySQL] mysql_real_connect:\n");
    dbg("    host="); dbg(host ? host : "(null)"); dbg("\n");
    dbg("    user="); dbg(user ? user : "(null)"); dbg("\n");
    dbg("    db="); dbg(db ? db : "(null)"); dbg("\n");
    if (!load_mysql_lib() || !real_mysql_real_connect) return NULL;
    MYSQL* r = (MYSQL*)real_mysql_real_connect(mysql, host, user, passwd, db, port, unix_socket, client_flag);
    dbg("  [MySQL] mysql_real_connect returned: "); dbg(r ? "OK\n" : "NULL\n");
    if (!r && real_mysql_error && mysql) {
        const char* err = real_mysql_error(mysql);
        if (err && *err) { dbg("  [MySQL] Error: "); dbg(err); dbg("\n"); }
    }
    return r;
}

MYSQL_RES* mysql_store_result(MYSQL* mysql) {
    if (!load_mysql_lib() || !real_mysql_store_result) return NULL;
    MYSQL_RES* r = (MYSQL_RES*)real_mysql_store_result(mysql);
    dbg("  [MySQL] mysql_store_result: "); dbg(r ? "got result\n" : "NULL\n");
    return r;
}

MYSQL_ROW mysql_fetch_row(MYSQL_RES* result) {
    if (!load_mysql_lib() || !real_mysql_fetch_row) return NULL;
    MYSQL_ROW r = real_mysql_fetch_row(result);
    dbg("  [MySQL] mysql_fetch_row: "); dbg(r ? "got row\n" : "no more rows\n");
    return r;
}

void mysql_free_result(MYSQL_RES* result) {
    if (!load_mysql_lib() || !real_mysql_free_result) return;
    real_mysql_free_result(result);
}

void mysql_close(MYSQL* mysql) {
    if (!load_mysql_lib() || !real_mysql_close) return;
    real_mysql_close(mysql);
}

unsigned long mysql_num_rows(MYSQL_RES* result) {
    if (!load_mysql_lib() || !real_mysql_num_rows) return 0;
    unsigned long r = (unsigned long)real_mysql_num_rows(result);
    dbg("  [MySQL] mysql_num_rows: "); dbg_int(r); dbg("\n");
    return r;
}

unsigned long mysql_affected_rows(MYSQL* mysql) {
    if (!load_mysql_lib() || !real_mysql_affected_rows) return 0;
    unsigned long r = (unsigned long)real_mysql_affected_rows(mysql);
    dbg("  [MySQL] mysql_affected_rows: "); dbg_int(r); dbg("\n");
    return r;
}

unsigned long mysql_insert_id(MYSQL* mysql) {
    if (!load_mysql_lib() || !real_mysql_insert_id) return 0;
    return (unsigned long)real_mysql_insert_id(mysql);
}

unsigned long mysql_real_escape_string(MYSQL* mysql, char* to, const char* from, unsigned long length) {
    if (!load_mysql_lib() || !real_mysql_real_escape_string) return 0;
    return real_mysql_real_escape_string(mysql, to, from, length);
}

int mysql_query(MYSQL* mysql, const char* query, unsigned int len) {
    dbg("  [MySQL] mysql_query: ");
    if (query) {
        // Zeige nur die ersten 100 Zeichen
        int show_len = strlen(query);
        if (show_len > 100) show_len = 100;
        write(1, query, show_len);
        if (strlen(query) > 100) dbg("...");
    }
    dbg("\n");
    
    if (!load_mysql_lib() || !real_mysql_query) {
        dbg("  [MySQL] mysql_query: library not loaded!\n");
        return -1;
    }
    int r = real_mysql_query(mysql, query);
    dbg("  [MySQL] mysql_query returned: "); dbg_int(r); dbg("\n");
    if (r != 0 && real_mysql_error) {
        const char* err = real_mysql_error(mysql);
        if (err && *err) { dbg("  [MySQL] Error: "); dbg(err); dbg("\n"); }
    }
    return r;
}

unsigned int mysql_errno(MYSQL* mysql) {
    if (!load_mysql_lib() || !real_mysql_errno) return 0;
    unsigned int r = real_mysql_errno(mysql);
    dbg("  [MySQL] mysql_errno: "); dbg_int(r); dbg("\n");
    return r;
}

const char* mysql_error(MYSQL* mysql) {
    if (!load_mysql_lib() || !real_mysql_error) return "";
    return real_mysql_error(mysql);
}

unsigned int mysql_num_fields(MYSQL_RES* result) {
    return 0;
}
