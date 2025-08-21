//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clilen, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    /* Create a socket. */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set up the server address. */
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    /* Bind the socket to the server address. */
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections. */
    listen(sockfd, 5);

    /* Accept incoming connections. */
    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            continue;
        }

        /* Read the request from the client. */
        n = read(newsockfd, buffer, 255);
        if (n < 0) {
            perror("ERROR reading from socket");
            close(newsockfd);
            continue;
        }

        /* Process the request. */
        if (strcmp(buffer, "on") == 0) {
            printf("light on\n");
        } else if (strcmp(buffer, "off") == 0) {
            printf("light off\n");
        } else {
            printf("unknown command\n");
        }

        /* Write the response to the client. */
        n = write(newsockfd, "OK", 2);
        if (n < 0) {
            perror("ERROR writing to socket");
            close(newsockfd);
            continue;
        }

        /* Close the connection with the client. */
        close(newsockfd);
    }

    /* Close the server socket. */
    close(sockfd);

    return 0;
}