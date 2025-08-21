//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define BUF_SIZE 1024

int main() {
    int fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd == 0) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(fd, 5) < 0) {
        printf("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        new_socket = accept(fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);

        if (new_socket < 0) {
            printf("accept");
            exit(EXIT_FAILURE);
        }

        char buffer[BUF_SIZE];
        memset(buffer, 0, BUF_SIZE);

        send(new_socket, "Welcome to the Retro Socket Server\r\n", strlen("Welcome to the Retro Socket Server\r\n"), 0);

        while (recv(new_socket, buffer, BUF_SIZE, 0) > 0) {
            printf("Received message: %s", buffer);
        }

        close(new_socket);
    }

    return 0;
}