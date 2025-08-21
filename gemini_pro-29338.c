//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(143);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the CAPABILITY command
    char *capability = "CAPABILITY\r\n";
    if (send(sockfd, capability, strlen(capability), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the CAPABILITY response
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the CAPABILITY response
    printf("%s", buffer);

    // Send the LOGIN command
    char *login = "LOGIN user password\r\n";
    if (send(sockfd, login, strlen(login), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the LOGIN response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the LOGIN response
    printf("%s", buffer);

    // Send the LIST command
    char *list = "LIST \"\" *\r\n";
    if (send(sockfd, list, strlen(list), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the LIST response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the LIST response
    printf("%s", buffer);

    // Send the SELECT command
    char *select = "SELECT Inbox\r\n";
    if (send(sockfd, select, strlen(select), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the SELECT response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the SELECT response
    printf("%s", buffer);

    // Send the FETCH command
    char *fetch = "FETCH 1 BODY[TEXT]\r\n";
    if (send(sockfd, fetch, strlen(fetch), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the FETCH response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the FETCH response
    printf("%s", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}