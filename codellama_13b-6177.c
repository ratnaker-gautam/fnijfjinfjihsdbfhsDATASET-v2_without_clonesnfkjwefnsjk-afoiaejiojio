//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: asynchronous
/*
 * Example asynchronous socket program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char **argv) {
    int sockfd, newsockfd, n;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    /* Initialize server address */
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    /* Bind the socket to the server address */
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sockfd, 3) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    /* Accept incoming connections */
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    /* Receive data from the client */
    n = recv(newsockfd, buffer, 256, 0);
    if (n < 0) {
        perror("Error receiving data");
        exit(1);
    }

    /* Echo the data back to the client */
    n = send(newsockfd, buffer, n, 0);
    if (n < 0) {
        perror("Error sending data");
        exit(1);
    }

    /* Close the socket */
    close(sockfd);

    return 0;
}