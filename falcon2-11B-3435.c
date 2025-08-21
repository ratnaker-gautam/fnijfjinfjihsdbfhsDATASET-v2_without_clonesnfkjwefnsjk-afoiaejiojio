//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define BUFSIZE 1024

int main() {
    // Create socket
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Create address structure
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    servaddr.sin_addr.s_addr = inet_addr("www.example.com");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error connecting");
        exit(EXIT_FAILURE);
    }

    // Send HTTP GET request
    char buf[BUFSIZE];
    sprintf(buf, "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Receive HTTP response
    char response[BUFSIZE];
    recv(sockfd, response, BUFSIZE, 0);

    // Check HTTP status code
    int status_code = atoi(response);
    if (status_code == 200) {
        printf("Website is up\n");
    } else {
        printf("Website is down\n");
    }

    // Close socket
    close(sockfd);

    return 0;
}