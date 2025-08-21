//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char sendbuf[BUF_SIZE];
    char recvbuf[BUF_SIZE];

    // Set up server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);
    servaddr.sin_port = htons(8080);

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send request for QoS information
    sprintf(sendbuf, "GET /qos HTTP/1.1\r\nHost: 127.0.0.1:8080\r\nConnection: close\r\n\r\n");
    n = send(sockfd, sendbuf, strlen(sendbuf), 0);
    if (n == -1) {
        printf("Error sending request\n");
        exit(1);
    }

    // Receive response
    n = recv(sockfd, recvbuf, BUF_SIZE, 0);
    if (n == -1) {
        printf("Error receiving response\n");
        exit(1);
    }

    // Print response
    printf("Response:\n%s\n", recvbuf);

    // Close socket
    close(sockfd);

    return 0;
}