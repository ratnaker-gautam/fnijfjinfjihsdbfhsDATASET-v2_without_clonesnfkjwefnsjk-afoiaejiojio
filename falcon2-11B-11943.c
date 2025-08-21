//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// Global Variables
int server_fd, portno;
int client_fd;
char buffer[100];

void create_socket() {
    struct sockaddr_in serv_addr;
    int opt = 1;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(server_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
}

void accept_connections() {
    struct sockaddr_in cli_addr;
    int addrlen = sizeof(cli_addr);
    client_fd = accept(server_fd, (struct sockaddr *)&cli_addr, &addrlen);
    if (client_fd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    bzero(buffer, sizeof(buffer));
    int bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Received message from client: %s\n", buffer);
}

void close_socket() {
    close(client_fd);
    close(server_fd);
}

int main() {
    create_socket();
    accept_connections();
    close_socket();
    return 0;
}