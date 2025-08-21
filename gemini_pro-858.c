//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(21);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send the username
    char username[] = "username";
    if (send(sockfd, username, strlen(username), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    char response[1024];
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", response);

    // Send the password
    char password[] = "password";
    if (send(sockfd, password, strlen(password), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", response);

    // List the files in the current directory
    char command[] = "ls";
    if (send(sockfd, command, strlen(command), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    while (recv(sockfd, response, sizeof(response), 0) > 0) {
        printf("%s\n", response);
    }

    // Close the socket
    close(sockfd);

    return 0;
}