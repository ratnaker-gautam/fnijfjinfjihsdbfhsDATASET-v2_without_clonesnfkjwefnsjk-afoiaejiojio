//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_REQUEST_SIZE];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, sizeof(client_addr))) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_REQUEST_SIZE);
            if (recv(client_socket, buffer, MAX_REQUEST_SIZE, 0) <= 0) {
                printf("Error receiving request\n");
                exit(1);
            }

            printf("Received request: %s", buffer);

            if (strstr(buffer, "GET")!= NULL) {
                char response[MAX_REQUEST_SIZE];
                sprintf(response, "HTTP/1.1 200 OK\r\n\r\nHello, World!");

                if (send(client_socket, response, strlen(response), 0) <= 0) {
                    printf("Error sending response\n");
                    exit(1);
                }

                break;
            } else {
                char response[MAX_REQUEST_SIZE];
                sprintf(response, "HTTP/1.1 404 Not Found\r\n\r\n");

                if (send(client_socket, response, strlen(response), 0) <= 0) {
                    printf("Error sending response\n");
                    exit(1);
                }
            }
        }

        close(client_socket);
    }

    return 0;
}