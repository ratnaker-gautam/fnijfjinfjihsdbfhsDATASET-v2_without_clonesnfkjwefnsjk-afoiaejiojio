//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    int sock, conn, port, i, n;
    char buffer[1024];
    struct sockaddr_in server, client;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Server listening on port 8080...\n");

    conn = accept(sock, (struct sockaddr *)&client, (socklen_t *)&n);
    if (conn < 0) {
        perror("Accept failed");
        exit(1);
    }

    printf("Client connected.\n");

    while (1) {
        n = recv(conn, buffer, 1024, 0);
        if (n < 0) {
            perror("Recv failed");
            exit(1);
        }
        printf("Client sent: %s\n", buffer);

        n = send(conn, buffer, n, 0);
        if (n < 0) {
            perror("Send failed");
            exit(1);
        }

        if (n == 0) {
            printf("Client disconnected.\n");
            break;
        }
    }

    close(conn);
    close(sock);

    return 0;
}