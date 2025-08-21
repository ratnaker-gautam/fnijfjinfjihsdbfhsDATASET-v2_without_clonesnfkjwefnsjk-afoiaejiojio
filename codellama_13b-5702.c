//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFLEN 1024

int main() {
    int sock, conn, bytes_recv, bytes_sent;
    struct sockaddr_in server, client;
    char buffer[BUFLEN];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        conn = accept(sock, (struct sockaddr *) &client, &client);
        if (conn < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        while (1) {
            bytes_recv = recv(conn, buffer, BUFLEN, 0);
            if (bytes_recv < 0) {
                perror("recv failed");
                exit(1);
            }
            if (bytes_recv == 0) {
                printf("Client closed connection\n");
                break;
            }

            printf("Received %d bytes from client\n", bytes_recv);

            bytes_sent = send(conn, buffer, bytes_recv, 0);
            if (bytes_sent < 0) {
                perror("send failed");
                exit(1);
            }
            printf("Sent %d bytes to client\n", bytes_sent);
        }

        close(conn);
    }

    close(sock);
    return 0;
}