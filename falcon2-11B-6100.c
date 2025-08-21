//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Assign socket to a specific port
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to a port
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 3);

    printf("Waiting for incoming connection\n");
    printf("Socket file descriptor: %d\n", sockfd);

    // Accept incoming connection
    sockfd = accept(sockfd, (struct sockaddr*)&serv_addr, (socklen_t*)&n);
    if (sockfd < 0) {
        perror("ERROR on accepting");
        exit(1);
    }

    printf("Connection accepted. Socket file descriptor: %d\n", sockfd);

    // Receive data from the client
    char buffer[1024];
    int bytes_read;

    bytes_read = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("ERROR receiving data");
        exit(1);
    }

    printf("Received: %s\n", buffer);

    // Send data to the client
    send(sockfd, "Hello, World!", sizeof("Hello, World!"), 0);

    // Close socket
    close(sockfd);

    return 0;
}