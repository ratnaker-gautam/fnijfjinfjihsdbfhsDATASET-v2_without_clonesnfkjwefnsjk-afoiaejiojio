//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[]) {
    int server_socket, new_socket, addrlen, opt = 1;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Error setting socket option");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    addrlen = sizeof(client_addr);
    while (1) {
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            bzero(buffer, 1024);
            if (recv(new_socket, buffer, 1024, 0) < 0) {
                perror("Error receiving data");
                exit(1);
            }

            printf("Received message: %s\n", buffer);

            if (strstr(buffer, "exit")!= NULL) {
                break;
            }

            send(new_socket, buffer, strlen(buffer), 0);
        }

        close(new_socket);
    }

    close(server_socket);
    return 0;
}