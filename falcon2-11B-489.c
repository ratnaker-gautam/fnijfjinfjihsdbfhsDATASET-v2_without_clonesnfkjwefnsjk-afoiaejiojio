//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, valread, valwrite;
    struct sockaddr_in server, client;
    char buffer[1024];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configure the socket
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    listen(sockfd, 5);

    while (1) {
        if ((valread = accept(sockfd, (struct sockaddr*)&client, (socklen_t*)&valwrite)) == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected\n");

        // Receive message from client
        if ((valread = recv(sockfd, buffer, sizeof(buffer), 0)) == -1) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);
        printf("Sending message back to client\n");

        // Send message back to client
        if ((valwrite = send(sockfd, buffer, strlen(buffer), 0)) == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        printf("Message sent to client\n");
    }

    close(sockfd);
    return 0;
}