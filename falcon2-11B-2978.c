//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Step 1: Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Step 2: Assigning local port number
    portno = 2000;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Step 3: Binding the socket to the local port number
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Step 4: Listening to the socket
    listen(sockfd, 5);

    // Step 5: Accepting connections
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection from: %s\n", inet_ntoa(cli_addr.sin_addr));

    // Step 6: Reading data from the client
    while (1) {
        bzero(buffer, 1024);
        clilen = read(newsockfd, buffer, 1024);
        if (clilen < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        } else if (clilen == 0) {
            break;
        } else {
            printf("Client: %s\n", buffer);
        }
    }

    // Step 7: Closing the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}