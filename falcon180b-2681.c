//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define TRUE   1
#define FALSE  0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_size;
    char buffer[MAX_LINE_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        printf("Error binding socket\n");
        exit(2);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(3);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        client_size = sizeof(client_address);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_address, &client_size);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        while (TRUE) {
            memset(buffer, 0, MAX_LINE_SIZE);
            if (recv(client_socket, buffer, MAX_LINE_SIZE, 0) <= 0) {
                printf("Error receiving data\n");
                break;
            }

            printf("Received message: %s", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data\n");
                break;
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}