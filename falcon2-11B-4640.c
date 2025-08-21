//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// Global Variables
int port = 1234;
char *server_address = "localhost";
int server_fd;
struct sockaddr_in server_addr;

// Function to initialize the server socket
void init_server_socket() {
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket error");
        exit(1);
    }

    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_address);
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind error");
        exit(1);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen error");
        exit(1);
    }
}

// Function to accept and handle a new client connection
void handle_client(int client_fd) {
    char buffer[256];
    bzero(buffer, sizeof(buffer));

    while (read(client_fd, buffer, sizeof(buffer)) > 0) {
        printf("Received: %s\n", buffer);
    }

    close(client_fd);
}

// Function to start the server and handle client connections
int main() {
    init_server_socket();

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);

        if (client_fd < 0) {
            perror("accept error");
            exit(1);
        }

        handle_client(client_fd);
    }

    return 0;
}