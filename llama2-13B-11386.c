//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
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

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct host_info *hosts = malloc(sizeof(struct host_info) * PORT_RANGE);
    if (hosts == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < PORT_RANGE; i++) {
        hosts[i].port = htons(i + 1);
        hosts[i].host[0] = '\0';
    }

    for (int i = 0; i < PORT_RANGE; i++) {
        char *host = gethostbyname(hosts[i].host, &hosts[i].port);
        if (host == NULL) {
            perror("gethostbyname failed");
            continue;
        }

        if (connect(sock, (struct sockaddr *)host, sizeof(*host)) < 0) {
            perror("connect failed");
            continue;
        }

        printf("%s:%d is open\n", hosts[i].host, hosts[i].port);

        close(sock);
    }

    free(hosts);
    return 0;
}