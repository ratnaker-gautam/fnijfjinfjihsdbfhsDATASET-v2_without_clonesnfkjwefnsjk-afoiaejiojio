//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(0);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    while (1) {
        port = 0;
        struct sockaddr_in client;
        socklen_t client_len = sizeof(client);

        if ((accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        port = ntohs(client.sin_port);

        if (port >= PORT_RANGE) {
            printf("Connection from %s on port %d\n", inet_ntoa(client.sin_addr), port);
        }

        recv(sock, buffer, 1024, 0);
        send(sock, "Hello, client!", 13, 0);
        recv(sock, buffer, 1024, 0);
    }

    close(sock);

    return 0;
}