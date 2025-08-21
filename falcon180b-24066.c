//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket, valread, sd;
    struct sockaddr_in address;
    char buffer[BUFFER_SIZE];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        sd = accept(server_socket, (struct sockaddr *)&address, sizeof(address));
        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s on port %d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            valread = read(sd, buffer, BUFFER_SIZE);

            if (valread <= 0) {
                break;
            }

            printf("Received message: %s", buffer);

            send(sd, buffer, strlen(buffer), 0);
        }

        close(sd);
    }

    return 0;
}