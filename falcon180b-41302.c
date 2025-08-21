//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    int addrlen = sizeof(serveraddr);
    char buffer[1024];
    char request[1024];
    char response[1024];

    // initialize server address
    memset(&serveraddr, 0, addrlen);
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serveraddr.sin_port = htons(8080);

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, addrlen) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // send GET request
    sprintf(request, "GET / HTTP/1.1\r\nHost: 127.0.0.1:8080\r\nConnection: close\r\n\r\n");
    send(sockfd, request, strlen(request), 0);

    // receive response
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received <= 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    // print response
    printf("Response:\n%s", buffer);

    // close socket
    close(sockfd);
    return 0;
}