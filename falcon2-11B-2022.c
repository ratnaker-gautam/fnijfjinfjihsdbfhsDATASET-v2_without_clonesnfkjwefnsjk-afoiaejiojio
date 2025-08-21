//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_MSG_SIZE 256

int main() {
    int server_fd, new_socket, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_MSG_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Chat server is up and running\n");

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &n)) < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Client %s:%d connected\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if ((n = recv(new_socket, buffer, MAX_MSG_SIZE, 0)) < 0) {
            perror("recv failed");
            exit(1);
        }

        printf("%s: %s\n", inet_ntoa(client_addr.sin_addr), buffer);

        send(new_socket, buffer, n, 0);

        close(new_socket);
    }

    close(server_fd);
    return 0;
}