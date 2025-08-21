//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define IMAP_PORT 143

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMAP_PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send a login request
    char *login_request = "LOGIN username password\r\n";
    if (send(sockfd, login_request, strlen(login_request), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the login response
    char login_response[1024];
    if (recv(sockfd, login_response, sizeof(login_response), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the login response
    printf("%s", login_response);

    // Close the socket
    close(sockfd);

    return 0;
}