//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: accurate
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    // Define server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080); // Replace 8080 with your port number
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace 127.0.0.1 with your server IP

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send request
    printf("Sending request...\n");
    n = write(sockfd, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n", 48);
    if (n < 0) {
        perror("write failed");
        exit(1);
    }

    // Read response
    printf("Reading response...\n");
    bzero(buffer, 1024);
    n = read(sockfd, buffer, 1024);
    if (n < 0) {
        perror("read failed");
        exit(1);
    }

    // Check response code
    if (buffer[0] == '3' && buffer[1] == '0' && buffer[2] == '1') {
        printf("Server is up and running.\n");
    } else {
        printf("Server is down.\n");
    }

    // Close socket
    close(sockfd);
    return 0;
}