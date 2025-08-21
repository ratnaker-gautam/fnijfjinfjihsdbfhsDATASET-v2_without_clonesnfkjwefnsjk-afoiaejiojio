//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

void error_handling(char *message);

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char message[MAX];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1)
        error_handling("socket failed");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error_handling("bind failed");

    listen(listen_socket, 3);

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket < 0)
            error_handling("accept failed");

        printf("Connection accepted\n");

        while (1) {
            bzero(message, MAX);

            if (recv(client_socket, message, MAX, 0) <= 0) {
                printf("Disconnected\n");
                close(client_socket);
                break;
            }

            printf("Received message: %s\n", message);

            if (send(client_socket, message, strlen(message), 0)!= strlen(message))
                error_handling("send failed");
        }
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}