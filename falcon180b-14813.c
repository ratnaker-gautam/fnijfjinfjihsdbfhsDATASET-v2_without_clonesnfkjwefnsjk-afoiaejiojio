//Falcon-180B DATASET v1.0 Category: Networking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define TRUE 1
#define FALSE 0
#define ERROR -1

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_size;
    char buffer[MAX_REQUEST_SIZE];
    int bytes_received;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == ERROR) {
        printf("Error creating socket\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == ERROR) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == ERROR) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (TRUE) {
        cli_size = sizeof(cli_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cli_size);
        if (conn_fd == ERROR) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE) {
            bytes_received = recv(conn_fd, buffer, MAX_REQUEST_SIZE, 0);
            if (bytes_received == 0) {
                printf("Client disconnected\n");
                close(conn_fd);
                break;
            }

            if (bytes_received == ERROR) {
                printf("Error receiving data\n");
                close(conn_fd);
                break;
            }

            printf("Received %d bytes of data\n", bytes_received);

            send(conn_fd, buffer, bytes_received, 0);
        }
    }

    close(listen_fd);
    return 0;
}