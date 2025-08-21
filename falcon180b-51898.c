//Falcon-180B DATASET v1.0 Category: Firewall ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int server_socket, client_socket, pid;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int addrlen = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5)) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Waiting for connection...\n");

        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);

        if (client_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        pid = fork();

        if (pid == 0) {
            close(server_socket);

            if (dup2(client_socket, 0) < 0) {
                perror("dup2");
                exit(EXIT_FAILURE);
            }

            if (dup2(client_socket, 1) < 0) {
                perror("dup2");
                exit(EXIT_FAILURE);
            }

            close(client_socket);

            execlp("firefox", "firefox", "https://www.google.com", NULL);

            perror("execlp");
            exit(EXIT_FAILURE);
        } else {
            close(client_socket);
        }
    }

    return 0;
}