//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 25

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Failed to create socket");
        return 1;
    }

    // Connect to the server
    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "localhost", &serv_addr.sin_addr) <= 0) {
        printf("Failed to set server address");
        return 1;
    }
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("Failed to connect to server");
        return 1;
    }

    // Send a mail message
    char message[] = "From: user@example.com\r\nTo: recipient@example.com\r\nSubject: Test\r\n\r\nHello, world!\r\n";
    send(sockfd, message, sizeof(message), 0);

    // Receive a response
    char buffer[1024];
    int bytes_read = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_read <= 0) {
        printf("Failed to receive response");
        return 1;
    }
    printf("Received: %s", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}