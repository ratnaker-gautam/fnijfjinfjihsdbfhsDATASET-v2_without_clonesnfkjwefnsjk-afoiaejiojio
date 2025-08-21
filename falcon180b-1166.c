//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT "8080"
#define SERVER "localhost"
#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket, new_socket, max_socket, client_len,
        bytes_received, total_bytes, i, opt = TRUE;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;
    fd_set master_socket, read_socket;
    char *message = "Welcome to the server! ";

    if (argc!= 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket!\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket!\n");
        return 1;
    }

    if (listen(listen_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket!\n");
        return 1;
    }

    FD_ZERO(&master_socket);
    FD_SET(listen_socket, &master_socket);
    max_socket = listen_socket;

    while (opt) {
        read_socket = master_socket;
        if (select(max_socket + 1, &read_socket, NULL, NULL, NULL) == -1) {
            printf("Error with select()!\n");
            break;
        }

        for (i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_socket)) {
                if (i == listen_socket) {
                    client_len = sizeof(client_addr);
                    new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_len);

                    if (new_socket == -1) {
                        printf("Error accepting connection!\n");
                        break;
                    }

                    FD_SET(new_socket, &master_socket);
                    if (new_socket > max_socket) {
                        max_socket = new_socket;
                    }

                    printf("New client connected on socket %d\n", new_socket);
                } else {
                    bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_socket);
                        printf("Client disconnected on socket %d\n", i);
                        continue;
                    }

                    total_bytes = 0;
                    while (total_bytes < bytes_received) {
                        send(i, message, strlen(message), 0);
                        total_bytes += strlen(message);
                    }
                }
            }
        }
    }

    close(listen_socket);
    return 0;
}