//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main() {
    int sockfd, ret;
    struct sockaddr_in server_addr;
    char buf[BUF_SIZE];
    char *ip_addr = "192.168.1.1";
    int port = 80;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip_addr, &server_addr.sin_addr);

    // Connect to server
    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        perror("connect");
        exit(1);
    }

    // Send request
    char *request = "GET / HTTP/1.1\r\nHost: 192.168.1.1\r\n\r\n";
    ret = send(sockfd, request, strlen(request), 0);
    if (ret == -1) {
        perror("send");
        exit(1);
    }

    // Receive response
    memset(buf, 0, BUF_SIZE);
    ret = recv(sockfd, buf, BUF_SIZE, 0);
    if (ret == -1) {
        perror("recv");
        exit(1);
    }

    // Print response
    printf("Response:\n%s\n", buf);

    // Close socket
    close(sockfd);

    return 0;
}