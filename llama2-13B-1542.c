//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", sock);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        if (getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
            perror("getpeername failed");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);
        printf("Received message: %s\n", buffer);

        char *message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        close(client_sock);
    }

    close(sock);
    return 0;
}