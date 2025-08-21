//Falcon2-11B DATASET v1.0 Category: Networking ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 100

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Create a server address struct
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    // Receive message from the client
    char buffer[MAXLINE];
    if (read(sockfd, buffer, MAXLINE) < 0) {
        perror("ERROR reading from socket");
        exit(EXIT_FAILURE);
    }

    // Send response to the client
    printf("Received message: %s\n", buffer);
    if (write(sockfd, "ACK!", 4) < 0) {
        perror("ERROR writing to socket");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}