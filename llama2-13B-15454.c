//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define IP_ADDRESS_SIZE 4

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    int i = 0;
    for (i = 0; i < PORT_RANGE; i++) {
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket creation failed");
            continue;
        }

        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = INADDR_ANY
        };

        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect failed");
            close(client_sock);
            continue;
        }

        int server_addr_len = sizeof(server_addr);
        getsockname(sock, (struct sockaddr *)&server_addr, &server_addr_len);
        printf("Server listening on port %d\n", ntohs(server_addr.sin_port));

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);
        printf("Client message: %s\n", buffer);

        close(client_sock);
    }

    close(sock);
    return 0;
}