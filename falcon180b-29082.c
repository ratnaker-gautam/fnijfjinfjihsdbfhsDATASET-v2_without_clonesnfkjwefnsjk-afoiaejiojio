//Falcon-180B DATASET v1.0 Category: Networking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BACKLOG 10

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void broadcast(int sock, const char *msg, int len) {
    char buf[1024];
    sprintf(buf, "%s (%d bytes)\n", msg, len);
    sendto(sock, buf, strlen(buf), 0, NULL, 0);
}

int main() {
    int sock, client_sock, addrlen, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        error("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("bind failed");
    }

    if (listen(sock, BACKLOG) == -1) {
        error("listen");
    }

    printf("Server is listening on port %d\n", SERVER_PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        new_socket = accept(sock, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket == -1) {
            error("accept");
        }

        printf("New client connected with IP address: %s and port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(new_socket, buffer, sizeof(buffer), 0) <= 0) {
                error("recv");
            }

            broadcast(sock, buffer, strlen(buffer));
        }

        close(new_socket);
    }

    return 0;
}