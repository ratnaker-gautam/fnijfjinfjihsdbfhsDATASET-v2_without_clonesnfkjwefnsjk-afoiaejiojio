//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    // Let's do this! Construct the socket, baby!
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed!");
        exit(1);
    }

    // Get ready to rock! Set up the server address.
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the server address, like a boss!
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Binding failed!");
        exit(1);
    }

    // Listen up! Time to accept connections like a pro.
    listen(sockfd, 5);

    // Loop forever, accepting connections like a champ!
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Accepting failed!");
            exit(1);
        }

        // Read the message from the client, but don't be shy!
        bzero(buffer, 256);
        int n = read(newsockfd, buffer, 255);
        if (n < 0) {
            perror("Reading failed!");
            exit(1);
        }

        // Check if it's a valid message, or else shame on you!
        if (strcmp(buffer, "Hello Firewall!") != 0) {
            write(newsockfd, "Invalid message!", 16);
            close(newsockfd);
            continue;
        }

        // Welcome the client with open arms, or maybe just a simple message.
        write(newsockfd, "Welcome to the Firewall!", 24);

        // Close the connection, because we're done here like a boss.
        close(newsockfd);
    }

    return 0;
}