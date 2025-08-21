//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void scan_ports(int sock) {
    struct port_info *ports;
    int i, j;

    ports = calloc(PORT_RANGE, sizeof(struct port_info));

    for (i = 0; i < PORT_RANGE; i++) {
        ports[i].port = htons(i + 1);
        ports[i].host = calloc(1, 10);
        strcpy(ports[i].host, "localhost");
    }

    for (i = 0; i < PORT_RANGE; i++) {
        for (j = 0; j < PORT_RANGE; j++) {
            if (i != j) {
                sendto(sock, &ports[i].port, sizeof(ports[i].port), 0, (struct sockaddr *)&ports[j], sizeof(ports[j]));
                recvfrom(sock, &ports[j].port, sizeof(ports[j].port), 0, (struct sockaddr *)&ports[i], sizeof(ports[i]));
            }
        }
    }

    for (i = 0; i < PORT_RANGE; i++) {
        printf("%d is open on %s\n", ports[i].port, ports[i].host);
    }

    free(ports);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    scan_ports(sock);

    close(sock);
    return 0;
}