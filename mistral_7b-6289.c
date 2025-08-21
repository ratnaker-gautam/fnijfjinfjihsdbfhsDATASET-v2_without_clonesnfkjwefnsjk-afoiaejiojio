//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_IP "192.168.1.100"
#define SERVER_PORT 1234

int main() {
    int sockfd, newsockfd, server_fd, read_size;
    struct sockaddr_in address, server_address;
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[1024] = {0};
    char message[100] = "Hello Server!";

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket created\n");

    // Forcefully attaching socket to the port 1234
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(1234);

    // Forcefully attaching socket to the port 1234
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Bind done\n");

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listen\n");

    // Accept incoming connection
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&server_address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Server at %s:%d connected\n", inet_ntoa(server_address.sin_addr), ntohs(server_address.sin_port));

    // Send message to the server
    send(newsockfd, message, strlen(message), 0);
    printf("Message sent to server\n");

    // Receive message from the server
    read_size = recv(newsockfd, buffer, 1024, 0);
    if (read_size <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Message received from server: %s\n", buffer);

    close(newsockfd);
    close(sockfd);

    return 0;
}