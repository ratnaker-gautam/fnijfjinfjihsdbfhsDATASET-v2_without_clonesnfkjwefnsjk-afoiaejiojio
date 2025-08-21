//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define HOST_MAX_LEN 100

struct host_info {
    int port;
    char host[HOST_MAX_LEN];
};

void init_hosts(struct host_info *hosts, int max_hosts) {
    int i;
    for (i = 0; i < max_hosts; i++) {
        hosts[i].port = rand() % PORT_RANGE;
        hosts[i].host[0] = '\0';
    }
}

void scan_hosts(struct host_info *hosts, int max_hosts) {
    int i;
    for (i = 0; i < max_hosts; i++) {
        char host_str[HOST_MAX_LEN];
        int port = hosts[i].port;
        struct sockaddr_in server_addr;
        socklen_t len = sizeof(server_addr);
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket failed");
            continue;
        }
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, hosts[i].host, &server_addr.sin_addr);
        connect(sock, (struct sockaddr *)&server_addr, len);
        printf("Connected to %s on port %d\n", hosts[i].host, port);
        close(sock);
    }
}

int main() {
    int max_hosts = 10;
    struct host_info hosts[max_hosts];
    init_hosts(hosts, max_hosts);
    scan_hosts(hosts, max_hosts);
    return 0;
}