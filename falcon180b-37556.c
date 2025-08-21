//Falcon-180B DATASET v1.0 Category: Chat server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS], client_addr_size, new_socket, i = 0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    fd_set readfds;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&readfds);
    FD_SET(server_socket, &readfds);

    while (1) {
        select(FD_SETSIZE, &readfds, NULL, NULL, NULL);

        for (i = 0; i < FD_SETSIZE; i++) {
            if (FD_ISSET(i, &readfds)) {
                if (i == server_socket) {
                    client_addr_size = sizeof(client_addr[i]);
                    new_socket = accept(server_socket, (struct sockaddr *)&client_addr[i], &client_addr_size);

                    if (new_socket!= -1) {
                        FD_SET(new_socket, &readfds);
                        i++;
                    } else {
                        printf("Error accepting connection\n");
                    }
                } else {
                    memset(buffer, 0, BUFFER_SIZE);
                    if (recv(i, buffer, BUFFER_SIZE, 0) == 0) {
                        close(i);
                        FD_CLR(i, &readfds);
                        i--;
                    } else {
                        send(i, buffer, strlen(buffer), 0);
                    }
                }
            }
        }
    }

    return 0;
}