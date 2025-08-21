//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: recursive
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

// Function to test internet speed
void testInternetSpeed(int sockfd) {
    int n;
    char buffer[1024];
    socklen_t len = sizeof(struct sockaddr_in);

    recv(sockfd, buffer, 1024, 0);
    printf("Download speed: %ld B/s\n", buffer[0]);

    recv(sockfd, buffer, 1024, 0);
    printf("Upload speed: %ld B/s\n", buffer[0]);

    recv(sockfd, buffer, 1024, 0);
    printf("Ping: %ld ms\n", buffer[0]);
}

int main() {
    int sockfd;
    struct sockaddr_in serverAddr;
    int opt = 1;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Error setting socket options");
        return 1;
    }

    // Set server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8888);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    // Test internet speed
    testInternetSpeed(sockfd);

    close(sockfd);
    return 0;
}