//Falcon2-11B DATASET v1.0 Category: Networking ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define MAX_DATA_SIZE 1024
#define BUFFER_SIZE 4096

int main()
{
    int server_fd, new_socket, num_connections, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&num_connections)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s\n", inet_ntoa(client_addr.sin_addr));

        if (fork() == 0) {
            close(new_socket);
            close(server_fd);

            while (read(0, buffer, MAX_DATA_SIZE) > 0) {
                write(1, buffer, strlen(buffer));
            }

            close(1);
            exit(EXIT_SUCCESS);
        }

        close(new_socket);
    }

    return 0;
}