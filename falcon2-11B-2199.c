//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("ERROR opening socket\n");
        return -1;
    }

    // Specify port number
    portno = 1025;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("ERROR on binding\n");
        return -1;
    }

    // Listen for connections
    listen(sockfd, 5);
    printf("Listening on port %d...\n", ntohs(serv_addr.sin_port));

    // Accept incoming connections
    clilen = sizeof(cli_addr);
    if ((portno = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
        printf("ERROR on accept\n");
        return -1;
    }

    printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

    // Read from socket
    if (recv(sockfd, buffer, 1024, 0) < 0) {
        printf("ERROR reading from socket\n");
        return -1;
    }

    // Print received data
    printf("Received: %s\n", buffer);

    // Send response
    sprintf(buffer, "Response from server\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        printf("ERROR writing to socket\n");
        return -1;
    }

    // Close socket
    close(sockfd);

    return 0;
}