// sendto_wrapper.c - Loggt alle sendto Aufrufe
#define _GNU_SOURCE
#include <stdio.h>
#include <dlfcn.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

typedef ssize_t (*sendto_t)(int, const void*, size_t, int, const struct sockaddr*, socklen_t);
typedef ssize_t (*recvfrom_t)(int, void*, size_t, int, struct sockaddr*, socklen_t*);

static sendto_t real_sendto = NULL;
static recvfrom_t real_recvfrom = NULL;

void print_hex(const unsigned char* data, int len) {
    fprintf(stderr, "  HEX: ");
    for (int i = 0; i < len && i < 50; i++) {
        fprintf(stderr, "%02X ", data[i]);
    }
    if (len > 50) fprintf(stderr, "...");
    fprintf(stderr, "\n");
}

ssize_t sendto(int sockfd, const void *buf, size_t len, int flags,
               const struct sockaddr *dest_addr, socklen_t addrlen) {
    if (!real_sendto) {
        real_sendto = (sendto_t)dlsym(RTLD_NEXT, "sendto");
    }
    
    // Log nur UDP Pakete (nicht zu groß)
    if (len > 0 && len < 1500) {
        struct sockaddr_in* addr = (struct sockaddr_in*)dest_addr;
        if (addr && addr->sin_family == AF_INET) {
            fprintf(stderr, "[SENDTO] len=%zu to %s:%d\n", 
                    len, inet_ntoa(addr->sin_addr), ntohs(addr->sin_port));
            print_hex((const unsigned char*)buf, len);
        }
    }
    
    return real_sendto(sockfd, buf, len, flags, dest_addr, addrlen);
}
