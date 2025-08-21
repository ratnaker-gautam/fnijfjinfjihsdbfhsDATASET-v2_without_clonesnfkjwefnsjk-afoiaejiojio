//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, new_socket, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Bind failed. Error");
        exit(1);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed. Error");
        exit(1);
    }

    while (1) {
        clilen = sizeof(cli_addr);
        new_socket = accept(server_fd, (struct sockaddr *)&cli_addr, &clilen);

        if (new_socket < 0) {
            perror("Accept failed. Error");
            exit(1);
        }

        printf("New client connected\n");
        while (1) {
            recv(new_socket, buffer, sizeof(buffer), 0);
            printf("%s", buffer);

            send(new_socket, buffer, sizeof(buffer), 0);
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}