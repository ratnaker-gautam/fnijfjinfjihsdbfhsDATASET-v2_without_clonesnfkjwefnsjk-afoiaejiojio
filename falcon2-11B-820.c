//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define BUFSIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char recvbuf[BUFSIZE], sendbuf[BUFSIZE];
    int portno;

    // Creating socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Filling server address structure
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Binding the socket to the port
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening to the socket
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 110...\n");

    // Accepting client connection
    if ((n = accept(sockfd, (struct sockaddr *)&servaddr, (socklen_t*)&portno)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Client %s:%d connected.\n", inet_ntoa(servaddr.sin_addr), ntohs(servaddr.sin_port));

    // Receive message from client
    recv(sockfd, recvbuf, BUFSIZE, 0);

    // Sending reply to client
    sprintf(sendbuf, "Hello from server!\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Closing the connection
    close(sockfd);

    return 0;
}