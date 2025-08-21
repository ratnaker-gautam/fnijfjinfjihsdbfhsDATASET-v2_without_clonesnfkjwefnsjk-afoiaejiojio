//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, new_sockfd, valread;
    struct sockaddr_in address, client_address;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE] = {0};
    char *message = "Hello from server";

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configure settings
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 3);

    printf("Listening on port %d...\n", PORT);

    // Accept incoming connection
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_address, (socklen_t*)&addrlen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read data from client
    valread = read(new_sockfd, buffer, BUFFER_SIZE);
    printf("Client message: %s\n", buffer);

    // Send message to client
    send(new_sockfd, message, strlen(message), 0);
    printf("Message sent to client\n");

    // Close the connection
    close(new_sockfd);
    close(sockfd);

    return 0;
}