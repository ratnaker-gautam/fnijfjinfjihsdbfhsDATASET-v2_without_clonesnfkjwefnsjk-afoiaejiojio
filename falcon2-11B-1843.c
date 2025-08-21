//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main() {
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Set up the address structure
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Failed to connect\n");
        return 1;
    }

    // Send a message to the server
    char message[] = "Hello, World!";
    int len = strlen(message);
    if (send(sockfd, message, len, 0) < 0) {
        printf("Failed to send message\n");
        return 1;
    }

    // Receive the server's response
    char response[1024];
    if (recv(sockfd, response, sizeof(response), 0) < 0) {
        printf("Failed to receive response\n");
        return 1;
    }

    // Print the server's response
    printf("Server's response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}