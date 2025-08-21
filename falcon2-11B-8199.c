//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: post-apocalyptic
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create socket file descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Assign port number
    portno = 12345;

    // Assign the server address
    memset((char *)&serv_addr, '\0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to a port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    addrlen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    // Send and receive data
    int data;
    while (1) {
        printf("Waiting for message...\n");
        data = read(newsockfd, &data, sizeof(data));
        if (data == 0) {
            printf("Client disconnected.\n");
            close(newsockfd);
            exit(0);
        }
        printf("Received: %d\n", data);
        printf("Sending back: %d\n", data);
        write(newsockfd, &data, sizeof(data));
    }
    return 0;
}