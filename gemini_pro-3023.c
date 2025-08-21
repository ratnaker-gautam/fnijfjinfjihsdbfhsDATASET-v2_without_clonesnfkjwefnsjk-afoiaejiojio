//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    // Let's get the party started!
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed. Try again, chucklehead!");
        exit(EXIT_FAILURE);
    }

    // Time to set up our fancy address
    memset(&serv_addr, 0, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind that socket to the address!
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Binding failed. You're like a kid with no shoes!");
        exit(EXIT_FAILURE);
    }

    // Let's listen for some crazy clients
    if (listen(sockfd, 5) < 0) {
        perror("Listening failed. Are you allergic to connections?");
        exit(EXIT_FAILURE);
    }

    // Wait for a client to come knocking
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Accepting failed. You're like a door that won't open!");
        exit(EXIT_FAILURE);
    }

    // Read the message from the client
    memset(buffer, 0, sizeof(buffer));
    if (read(newsockfd, buffer, 256) < 0) {
        perror("Reading failed. You're like a book with no words!");
        exit(EXIT_FAILURE);
    }

    // Time to respond with some witty banter
    const char *response = "Why did the chicken cross the road? To get to the other side, silly goose!";
    if (write(newsockfd, response, strlen(response)) < 0) {
        perror("Writing failed. You're like a pen with no ink!");
        exit(EXIT_FAILURE);
    }

    // Close the connection and wave goodbye
    close(newsockfd);
    close(sockfd);

    return 0;
}