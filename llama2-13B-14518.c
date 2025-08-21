//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket...\n");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server...\n");
        return 1;
    }

    char buffer[1024];
    memset(buffer, 0, 1024);

    for (int i = 0; i < PORT_RANGE; i++) {
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = inet_addr("127.0.0.1")
        };

        socklen_t client_len = sizeof(client_addr);

        if (getsockname(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
            printf("Error getting socket name...\n");
            return 1;
        }

        printf("Client address: %s\n", inet_ntoa(client_addr.sin_addr));

        if (send(sock, buffer, 1024, 0) < 0) {
            printf("Error sending data...\n");
            return 1;
        }

        if (recv(sock, buffer, 1024, 0) < 0) {
            printf("Error receiving data...\n");
            return 1;
        }

        printf("Received data: %s\n", buffer);
    }

    close(sock);
    return 0;
}