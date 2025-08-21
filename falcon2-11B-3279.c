//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>
#include <netinet/tcp.h>
#include <sys/time.h>

#define MAX_CLIENTS 10
#define PORT 12345
#define BUF_SIZE 1024
#define SERVER_ADDR "127.0.0.1"
#define SERVER_PORT "12345"

int main() {
    int server_fd, client_fd, len;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[BUF_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    while (1) {
        int new_fd;

        if ((new_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&len)) < 0) {
            perror("Error accepting client");
            exit(1);
        }

        if (new_fd > MAX_CLIENTS) {
            printf("Too many clients, closing connection\n");
            close(new_fd);
            continue;
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while ((len = recv(new_fd, buffer, BUF_SIZE, 0)) > 0) {
            printf("Received data: %s\n", buffer);
            send(new_fd, buffer, len, 0);
        }

        printf("Client disconnected\n");
        close(new_fd);
    }

    return 0;
}