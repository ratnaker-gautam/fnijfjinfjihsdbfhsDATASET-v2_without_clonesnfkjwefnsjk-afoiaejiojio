//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Initialize variables
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buf[1000];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set up server address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(110);

    // Bind socket to local address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Listening for incoming connections...\n");

    // Accept incoming connection
    sockfd = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t*)&portno);
    if (sockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to client.\n");

    // Receive data from client
    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    // Send data to client
    write(sockfd, buf, n);

    printf("Sent data to client.\n");

    // Close socket
    close(sockfd);

    return 0;
}