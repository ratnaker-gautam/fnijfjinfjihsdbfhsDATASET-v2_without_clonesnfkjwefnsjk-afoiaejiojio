//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define BACKLOG 10
#define MAX_SIZE 1024

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);

        if (client_socket == -1) {
            perror("accept");
        } else {
            printf("Connection accepted\n");

            while (1) {
                memset(buffer, 0, MAX_SIZE);
                ssize_t bytes_received = recv(client_socket, buffer, MAX_SIZE, 0);

                if (bytes_received == 0) {
                    printf("Client disconnected\n");
                    close(client_socket);
                    break;
                } else if (bytes_received == -1) {
                    perror("recv");
                    close(client_socket);
                    break;
                }

                printf("Message received: %s\n", buffer);

                if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                    perror("send");
                    close(client_socket);
                    break;
                }
            }
        }
    }

    return 0;
}