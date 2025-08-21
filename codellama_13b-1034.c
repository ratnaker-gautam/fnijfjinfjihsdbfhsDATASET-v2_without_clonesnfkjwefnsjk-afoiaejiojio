//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAX_BUF 1024
#define MAX_CLIENTS 10

int main() {
    int sock, new_sock, client_len;
    struct sockaddr_in server, client;
    char buffer[MAX_BUF];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sock, MAX_CLIENTS);

    printf("Server started on port %d\n", PORT);

    while (1) {
        client_len = sizeof(client);
        new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (new_sock < 0) {
            perror("accept");
            exit(1);
        }

        printf("New client connected\n");

        while (1) {
            memset(buffer, 0, MAX_BUF);
            if (read(new_sock, buffer, MAX_BUF) < 0) {
                perror("read");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "quit") == 0) {
                printf("Client disconnected\n");
                break;
            }

            if (send(new_sock, buffer, strlen(buffer), 0) < 0) {
                perror("send");
                break;
            }
        }

        close(new_sock);
    }

    close(sock);

    return 0;
}