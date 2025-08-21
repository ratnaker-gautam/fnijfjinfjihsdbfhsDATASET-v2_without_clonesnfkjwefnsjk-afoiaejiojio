//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>

#define PORT 80
#define BUFFERSIZE 1024

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[BUFFERSIZE];
    char *url = "http://www.google.com";

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    // Connect to the server
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton() failed");
        return 1;
    }
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        return 1;
    }

    // Send HTTP request
    snprintf(buffer, BUFFERSIZE, "GET /%s HTTP/1.1\r\nHost: www.google.com\r\n\r\n", url);
    write(sockfd, buffer, strlen(buffer));

    // Receive response
    bzero(buffer, BUFFERSIZE);
    n = read(sockfd, buffer, BUFFERSIZE);
    buffer[n] = '\0';
    printf("Response: %s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}