//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080
#define MAX_BUFFER 1000
#define MAX_CLIENTS 5

int main(int argc, char *argv[])
{
    int server_fd, new_socket, new_socket_accept, bytes_recvd, client_fd, portno, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, MAX_CLIENTS);

    while (1) {
        new_socket_accept = accept(server_fd, (struct sockaddr *) &client_addr, &n);
        if (new_socket_accept == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s\n", inet_ntoa(client_addr.sin_addr));

        for (;;) {
            bytes_recvd = recv(new_socket_accept, buffer, MAX_BUFFER, 0);
            if (bytes_recvd < 0) {
                perror("recv failed");
                close(new_socket_accept);
                break;
            }

            if (bytes_recvd == 0) {
                printf("Client disconnected\n");
                close(new_socket_accept);
                break;
            }

            send(new_socket_accept, buffer, bytes_recvd, 0);
        }
    }

    close(server_fd);
    return 0;
}