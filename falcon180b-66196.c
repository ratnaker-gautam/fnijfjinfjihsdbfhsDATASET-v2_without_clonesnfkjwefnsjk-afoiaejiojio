//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_DATA 100
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        error("socket failed");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("bind failed");
    }

    if (listen(sock, 5) == -1) {
        error("listen");
    }

    printf("Server listening on port %d\n", PORT);

    char buffer[MAX_DATA];
    while (1) {
        int addr_len = sizeof(struct sockaddr_in);
        int client_sock = accept(sock, (struct sockaddr *)&server_addr, (socklen_t*)&addr_len);

        if (client_sock == -1) {
            error("accept");
        }

        printf("Client connected\n");

        while (1) {
            memset(buffer, 0, sizeof(buffer));

            if (recv(client_sock, buffer, MAX_DATA, 0) == 0) {
                close(client_sock);
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "STOP") == 0) {
                break;
            }
        }
    }

    close(sock);
    return 0;
}