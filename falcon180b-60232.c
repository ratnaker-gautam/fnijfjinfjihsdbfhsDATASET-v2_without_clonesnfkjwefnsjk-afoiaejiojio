//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define PORT 8080
#define MAX 100

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int opt = 1;
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in master_addr;

    if (master_socket == -1) {
        error_handling("socket failed");
        exit(EXIT_FAILURE);
    }

    master_addr.sin_family = AF_INET;
    master_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    master_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&master_addr, sizeof(master_addr)) < 0) {
        error_handling("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(master_socket, 3) < 0) {
        error_handling("listen");
        exit(EXIT_FAILURE);
    }

    int client_socket;
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);

    while (1) {
        client_socket = accept(master_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            error_handling("accept");
            exit(EXIT_FAILURE);
        }

        char buffer[MAX];
        if (recv(client_socket, buffer, MAX, 0) <= 0) {
            error_handling("recv");
            exit(EXIT_FAILURE);
        }

        send(client_socket, "Welcome to the Tower of Hanoi game!", strlen("Welcome to the Tower of Hanoi game!"), 0);
        close(client_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}