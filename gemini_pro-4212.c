//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 5000

int main() {
    int sockfd, newsockfd, clientlen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Initialize the server address */
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    /* Bind the socket to the server address */
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections */
    listen(sockfd, 5);

    /* Accept incoming connections */
    while (1) {
        clientlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clientlen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        /* Read data from the client */
        bzero(buffer, 256);
        if (read(newsockfd, buffer, 255) < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        /* Print the data from the client */
        printf("Received: %s\n", buffer);

        /* Write data to the client */
        bzero(buffer, 256);
        strcpy(buffer, "Hello, world!");
        if (write(newsockfd, buffer, strlen(buffer)) < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        /* Close the connection */
        close(newsockfd);
    }

    /* Close the socket */
    close(sockfd);
    return 0;
}