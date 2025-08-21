//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 80

void ping(char* hostname, int timeout, int count) {
    if (count == 0) {
        printf("Ping timeout: %s\n", hostname);
        return;
    }
    int sockfd, sin_size, n;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    sin_size = sizeof(serv_addr);
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        printf("Invalid hostname\n");
        return;
    }
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sin_size) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }
    n = send(sockfd, "GET / HTTP/1.1\r\n\r\n", 36, 0);
    if (n < 0) {
        perror("sendto failed");
        exit(EXIT_FAILURE);
    }
    if (recv(sockfd, &n, 4, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
    close(sockfd);
    if (n!= 200) {
        printf("Connection failed: %s\n", hostname);
    }
    ping(hostname, timeout, count - 1);
}

int main() {
    ping("www.google.com", 3, 5);
    return 0;
}