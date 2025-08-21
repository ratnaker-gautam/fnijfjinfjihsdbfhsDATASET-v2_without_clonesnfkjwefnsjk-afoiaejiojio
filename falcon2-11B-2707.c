//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <stdlib.h>

// Server function
void server(int port) {
    struct sockaddr_in server_address;
    int sockfd, newsockfd, portno;
    char buffer[256];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Fill server_address struct
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);

    // Bind socket to local address and port
    if (bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Listening for connections...\n");

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    printf("Connection from: %s\n", inet_ntoa(server_address.sin_addr));

    // Receive data from client
    bzero(buffer, 256);
    recv(newsockfd, buffer, 255, 0);

    // Process data
    printf("Received data: %s\n", buffer);

    // Send response
    send(newsockfd, "Thank you for connecting!", strlen("Thank you for connecting!"), 0);

    // Close connection
    close(newsockfd);
}

// Client function
void client(int port) {
    struct sockaddr_in server_address;
    int sockfd, newsockfd, portno;
    char buffer[256];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Fill server_address struct
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_address.sin_port = htons(port);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send data to server
    bzero(buffer, 256);
    printf("Sending data: %s\n", buffer);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive response from server
    bzero(buffer, 256);
    recv(sockfd, buffer, 255, 0);

    // Process response
    printf("Received response: %s\n", buffer);

    // Close connection
    close(sockfd);
}

int main() {
    server(8080);
    return 0;
}