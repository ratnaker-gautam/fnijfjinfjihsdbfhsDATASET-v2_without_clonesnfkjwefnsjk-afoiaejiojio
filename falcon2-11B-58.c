//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_HOSTS 1000
#define MAX_BUF 1024

typedef struct {
    char ip[INET_ADDRSTRLEN];
    char hostname[MAX_HOSTS];
} host_t;

int main(int argc, char *argv[]) {
    host_t hosts[MAX_HOSTS];
    int i, j, k;
    char buf[MAX_BUF], buffer[MAX_BUF], hostname[MAX_HOSTS], *ptr;

    if (argc < 2) {
        printf("Usage: %s <network-address>\n", argv[0]);
        exit(1);
    }

    printf("Hostname IP Address\n");

    for (i = 0; i < MAX_HOSTS; i++) {
        hosts[i].ip[0] = '\0';
        hosts[i].hostname[0] = '\0';
    }

    for (i = 0; i < MAX_BUF; i++) {
        buf[i] = '\0';
    }

    strncpy(hostname, argv[1], MAX_HOSTS - 1);
    hostname[MAX_HOSTS - 1] = '\0';

    strncpy(buffer, argv[1], MAX_BUF - 1);
    buffer[MAX_BUF - 1] = '\0';

    inet_pton(AF_INET, argv[1], &hosts[0].ip);

    for (j = 0; j < MAX_HOSTS; j++) {
        for (k = 0; k < MAX_BUF; k++) {
            if (buffer[k] == '.') {
                ptr = &(hosts[j].hostname[k]);
                ptr[0] = '\0';
                ptr[1] = '\0';
            }
        }
    }

    for (i = 0; i < MAX_HOSTS; i++) {
        printf("%s %s\n", hosts[i].ip, hosts[i].hostname);
    }

    return 0;
}