//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Server-side Chat server

int main() {
    // Create a TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket creation failed");
        return 1;
    }

    // Create an INET, IPv4 socket address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the address structure
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        return 1;
    }

    // Start listening on the socket
    if (listen(server_fd, 5) == -1) {
        perror("listen failed");
        return 1;
    }

    // Accept a connection on the socket
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1) {
        perror("accept failed");
        return 1;
    }

    // Receive message from client
    char buf[100];
    bzero(buf, 100);
    int n = recv(client_fd, buf, 100, 0);
    if (n <= 0) {
        perror("recv failed");
        return 1;
    }
    printf("%s\n", buf);

    // Send message back to client
    bzero(buf, 100);
    sprintf(buf, "Hello, this is a chat server. Type your message: ");
    send(client_fd, buf, strlen(buf), 0);
    while (1) {
        bzero(buf, 100);
        int n = recv(client_fd, buf, 100, 0);
        if (n <= 0) {
            perror("recv failed");
            return 1;
        }
        printf("%s\n", buf);
        bzero(buf, 100);
        sprintf(buf, "You: %s", buf);
        send(client_fd, buf, strlen(buf), 0);
    }
    close(client_fd);
    close(server_fd);

    return 0;
}