//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define BUFFERSIZE 1024
#define BACKLOG 5

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFERSIZE];
    int addrlen;
    int newsockfd;
    int opt = TRUE;
    int max_clients = 5;

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        addrlen = sizeof(client_addr);
        if ((newsockfd = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        if (max_clients == 5) {
            printf("Maximum clients reached\n");
            close(newsockfd);
            continue;
        }

        printf("New client connected\n");
        fflush(stdout);
        max_clients++;

        while (TRUE) {
            memset(buffer, 0, BUFFERSIZE);
            if (recv(newsockfd, buffer, BUFFERSIZE, 0) <= 0) {
                printf("Client disconnected\n");
                close(newsockfd);
                max_clients--;
                break;
            }

            printf("Received message: %s\n", buffer);
            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    close(listen_socket);
    return 0;
}