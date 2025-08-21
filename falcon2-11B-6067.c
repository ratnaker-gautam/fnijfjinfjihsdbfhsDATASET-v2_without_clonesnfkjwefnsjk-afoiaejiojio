//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: brave
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Set up address struct
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        return 1;
    }

    struct timeval tv;
    tv.tv_sec = 1;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv, sizeof(tv));

    // Send and receive data
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    ssize_t n = send(sockfd, "Hello, server!", sizeof("Hello, server!") - 1, 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    printf("Received: %s\n", buf);

    // Close socket
    close(sockfd);

    return 0;
}