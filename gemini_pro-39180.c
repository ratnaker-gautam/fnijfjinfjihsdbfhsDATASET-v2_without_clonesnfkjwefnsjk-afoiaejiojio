//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main(int argc, char **argv) {
    // Declarations
    int sockfd, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];
    char *welcome_msg = "**Welcome to the Retro Socket Server**\n>";

    // Socket Creation
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Bind
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    // Accept
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    // Send Welcome Message
    n = write(newsockfd, welcome_msg, strlen(welcome_msg));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }

    // Main Communication Loop
    while (1) {
        // Receive Message from Client
        bzero(buffer, 256);
        n = read(newsockfd, buffer, 255);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("Client: %s\n", buffer);

        // Process Message and Send Response
        char *response;
        if (strcmp(buffer, "quit\n") == 0) {
            response = "Goodbye from the Retro Server!\n>";
        } else {
            response = "Your message was: ";
            strcat(response, buffer);
            strcat(response, "\n>");
        }
        
        // Write Response to Client
        n = write(newsockfd, response, strlen(response));
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }
    }

    // Close Sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}