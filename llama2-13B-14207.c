//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

struct host_info {
    int port;
    char host[MAX_HOST_LEN];
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    struct host_info *hosts = malloc(sizeof(struct host_info) * PORT_RANGE);
    if (hosts == NULL) {
        perror("malloc() failed");
        return 1;
    }

    int i = 0;
    for (i = 0; i < PORT_RANGE; i++) {
        hosts[i].port = htons(i + 1);
        hosts[i].host[0] = '\0';
    }

    int j = 0;
    for (j = 0; j < PORT_RANGE; j++) {
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(hosts[j].port);
        inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect() failed");
            continue;
        }

        printf("Connected to %s on port %d\n", hosts[j].host, hosts[j].port);
        // Do something with the connection...
        // ...

        close(sock);
    }

    free(hosts);
    return 0;
}