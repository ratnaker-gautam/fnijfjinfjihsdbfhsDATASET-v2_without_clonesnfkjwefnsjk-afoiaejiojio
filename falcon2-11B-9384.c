//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, valread;
    socklen_t clilen;
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    memset((char *) &servaddr, '0', sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("ERROR on listening");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    clilen = sizeof(cliaddr);
    if ((valread = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen)) == -1) {
        perror("ERROR on accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    // Read data from the client
    char buf[1024];
    if ((valread = recv(sockfd, buf, sizeof(buf), 0)) == -1) {
        perror("ERROR on recv");
        exit(EXIT_FAILURE);
    }
    printf("Received data: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}