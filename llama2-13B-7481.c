//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

struct connection {
    int sock;
    char *host;
    uint16_t port;
};

void init_connections(struct connection *connections, int max_connections) {
    int i;
    for (i = 0; i < max_connections; i++) {
        connections[i].sock = -1;
        connections[i].host = NULL;
        connections[i].port = 0;
    }
}

void scan_ports(struct connection *connections, int port_range) {
    int i, j;
    for (i = 0; i < port_range; i++) {
        for (j = 0; j < MAX_CONNECTIONS; j++) {
            if (connections[j].sock == -1) {
                connections[j].sock = socket(AF_INET, SOCK_STREAM, 0);
                if (connections[j].sock == -1) {
                    perror("socket creation failed");
                    continue;
                }
                break;
            }
        }
        if (j == MAX_CONNECTIONS) {
            printf("Error: Maximum number of connections reached (%d)\n", MAX_CONNECTIONS);
            continue;
        }
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(i);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
        connect(connections[j].sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
        printf("Connection established to %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));
        char buffer[1024];
        read(connections[j].sock, buffer, 1024);
        printf("Received message from %s:%d: %s\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port), buffer);
        close(connections[j].sock);
    }
}

int main() {
    struct connection connections[MAX_CONNECTIONS];
    init_connections(connections, MAX_CONNECTIONS);
    scan_ports(connections, PORT_RANGE);
    return 0;
}