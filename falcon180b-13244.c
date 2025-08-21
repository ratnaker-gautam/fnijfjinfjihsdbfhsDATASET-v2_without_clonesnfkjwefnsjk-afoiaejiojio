//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main(int argc, char **argv) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(sock, 10) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    while (1) {
        printf("Waiting for client to connect...\n");
        socklen_t client_size = sizeof(client_addr);
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_size);
        if (client_sock == -1) {
            printf("Error accepting client\n");
            continue;
        }

        printf("Client connected\n");
        char buffer[BUF_SIZE];
        while (1) {
            memset(buffer, 0, BUF_SIZE);
            int bytes_received = recv(client_sock, buffer, BUF_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                close(client_sock);
                break;
            }

            printf("Received message: %s\n", buffer);
        }
    }

    close(sock);
    return 0;
}