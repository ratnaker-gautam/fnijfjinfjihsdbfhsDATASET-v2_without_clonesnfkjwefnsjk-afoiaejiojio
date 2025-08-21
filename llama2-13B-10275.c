//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void scan_ports(int sock) {
    struct port_info *ports;
    int i, j;

    ports = malloc(PORT_RANGE * sizeof(struct port_info));
    if (!ports) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < PORT_RANGE; i++) {
        ports[i].port = htons(i + 1);
        ports[i].host = "localhost";
    }

    for (i = 0; i < PORT_RANGE; i++) {
        for (j = i + 1; j < PORT_RANGE; j++) {
            if (ports[i].port == ports[j].port) {
                ports[i].host = ports[j].host;
                break;
            }
        }
    }

    for (i = 0; i < PORT_RANGE; i++) {
        if (connect(sock, (struct sockaddr *)&ports[i].port, sizeof(ports[i].port)) == 0) {
            printf("%s:%d is open\n", ports[i].host, ntohs(ports[i].port));
        } else {
            printf("%s:%d is closed\n", ports[i].host, ntohs(ports[i].port));
        }
    }

    free(ports);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    scan_ports(sock);

    close(sock);
    return 0;
}