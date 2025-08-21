//Code Llama-13B DATASET v1.0 Category: Networking ; Style: peaceful
// C Networking Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];
    char message[] = "Hello, Client!";

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Setting up address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    // Binding address and port to socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listening to socket
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accepting incoming connection
    if ((new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("accept failed");
        exit(1);
    }

    // Receiving message from client
    if (recv(new_fd, buffer, 1024, 0) < 0) {
        perror("recv failed");
        exit(1);
    }

    // Sending message to client
    if (send(new_fd, message, strlen(message), 0) < 0) {
        perror("send failed");
        exit(1);
    }

    // Closing socket
    if (close(new_fd) < 0) {
        perror("close failed");
        exit(1);
    }

    return 0;
}