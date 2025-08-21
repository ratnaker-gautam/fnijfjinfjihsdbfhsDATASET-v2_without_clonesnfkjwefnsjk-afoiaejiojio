//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(143);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the login command
    char *login = "LOGIN username password\r\n";
    if (send(sockfd, login, strlen(login), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the login response
    char buf[1024];
    int n;
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) == -1) {
        perror("recv");
        return 1;
    }

    // Print the login response
    printf("%s", buf);

    // Send the list command
    char *list = "LIST \"\"\r\n";
    if (send(sockfd, list, strlen(list), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the list response
    if ((n = recv(sockfd, buf, sizeof(buf), 0)) == -1) {
        perror("recv");
        return 1;
    }

    // Print the list response
    printf("%s", buf);

    // Close the connection
    close(sockfd);

    return 0;
}