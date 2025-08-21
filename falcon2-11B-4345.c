//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT 8080

int main() {
    int sockfd, valread;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the socket address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a request
    printf("Enter a request: ");
    fgets(buffer, 1024, stdin);

    valread = send(sockfd, buffer, strlen(buffer), 0);
    if (valread < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    memset(buffer, 0, sizeof(buffer));
    valread = recv(sockfd, buffer, sizeof(buffer), 0);
    if (valread < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}