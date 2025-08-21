//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        read(client_sock, buffer, 1024);

        if (strcmp(buffer, "PEACEFUL_CONNECTION") == 0) {
            printf("Allowing connection from %s...\n", inet_ntoa(server_addr.sin_addr));
            while (1) {
                char send_buffer[1024];
                read(client_sock, send_buffer, 1024);
                send(sock, send_buffer, strlen(send_buffer), 0);
            }
        } else {
            printf("Dropping connection from %s...\n", inet_ntoa(server_addr.sin_addr));
            close(client_sock);
        }
    }

    close(sock);
    return 0;
}