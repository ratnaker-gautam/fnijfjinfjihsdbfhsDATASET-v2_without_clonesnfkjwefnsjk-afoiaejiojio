//Falcon-180B DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket, new_socket, max_socket, client_length, bytes_received;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    fd_set master_socket, read_socket;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master_socket);
    FD_ZERO(&read_socket);

    FD_SET(server_socket, &master_socket);
    max_socket = server_socket;

    while (1) {
        read_socket = master_socket;

        if (select(max_socket + 1, &read_socket, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_socket)) {
                if (i == server_socket) {
                    client_length = sizeof(client_addr);
                    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_length);

                    if (client_socket < 0) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }

                    FD_SET(client_socket, &master_socket);

                    if (client_socket > max_socket) {
                        max_socket = client_socket;
                    }

                    printf("Client connected with IP address: %s and port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                } else {
                    bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received <= 0) {
                        if (bytes_received == 0) {
                            printf("Client disconnected\n");
                        } else {
                            perror("recv");
                        }

                        close(i);
                        FD_CLR(i, &master_socket);
                    } else {
                        buffer[bytes_received] = '\0';
                        printf("Message from client: %s\n", buffer);

                        for (int j = 0; j <= max_socket; j++) {
                            if (FD_ISSET(j, &master_socket) && j!= server_socket && j!= i) {
                                send(j, buffer, strlen(buffer), 0);
                            }
                        }
                    }
                }
            }
        }
    }

    return 0;
}