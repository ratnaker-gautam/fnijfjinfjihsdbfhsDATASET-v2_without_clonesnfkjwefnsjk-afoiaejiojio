//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_size;
    char buffer[MAX_LINE];
    int bytes_received;
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 25\r\n\r\nHello, World!";

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Socket creation failed.\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed.\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        printf("Listen failed.\n");
        exit(1);
    }

    while (TRUE) {
        addr_size = sizeof(client_addr);
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            printf("Accept failed.\n");
            exit(1);
        }

        bytes_received = 0;
        while ((bytes_received = recv(client_socket, buffer, MAX_LINE, 0)) > 0) {
            if (send(client_socket, response, strlen(response), 0) < 0) {
                printf("Send failed.\n");
                exit(1);
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}