//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char send_buffer[1024];
    char recv_buffer[2048];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    portno = 80;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    strcpy(send_buffer, "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n");

    n = send(sockfd, send_buffer, strlen(send_buffer), 0);

    if (n < 0) {
        printf("Error sending data\n");
        exit(0);
    }

    bzero(recv_buffer, 2048);

    n = recv(sockfd, recv_buffer, 2048, 0);

    if (n < 0) {
        printf("Error receiving data\n");
        exit(0);
    }

    printf("Received data: %s", recv_buffer);

    close(sockfd);

    return 0;
}