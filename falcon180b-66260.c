//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int master_socket, client_socket, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket.\n");
        exit(1);
    }

    if (listen(master_socket, BACKLOG) == -1) {
        printf("Error listening on socket.\n");
        exit(1);
    }

    printf("Server is listening on port %d.\n", PORT);

    while (1) {
        client_len = sizeof(client_addr);
        if ((client_socket = accept(master_socket, (struct sockaddr *)&client_addr, &client_len)) == -1) {
            printf("Error accepting connection.\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);
            if (recv(client_socket, buffer, MAX_LINE, 0) <= 0) {
                printf("Error receiving data.\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data.\n");
                break;
            }
        }

        close(client_socket);
    }

    close(master_socket);
    return 0;
}