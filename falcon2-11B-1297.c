//Falcon2-11B DATASET v1.0 Category: Networking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int server_fd, new_socket_fd;
    struct sockaddr_in server_address;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(12345);

    if (bind(server_fd, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    for (;;) {
        new_socket_fd = accept(server_fd, (struct sockaddr *) NULL, NULL);
        if (new_socket_fd < 0) {
            perror("accept");
            exit(1);
        }

        while (1) {
            printf("Enter a command: ");
            fgets(buffer, sizeof(buffer), stdin);
            strcpy(buffer, "exit");
            if (strcmp(buffer, "exit") == 0)
                break;

            if (send(new_socket_fd, buffer, strlen(buffer), 0) < 0) {
                perror("send");
                exit(1);
            }

            printf("Received: %s\n", buffer);

            bzero(buffer, sizeof(buffer));
        }

        close(new_socket_fd);
    }

    close(server_fd);
    return 0;
}