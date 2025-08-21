//MISTRAL-7B DATASET v1.0 Category: Building a POP3 Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <ctype.h>
#define PORT 110

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[2048];
    ssize_t recv_size;
    char *user, *pass;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    user = argv[2];
    pass = argv[3];

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        die("ERROR opening socket");

    // Connect to server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0)
        die("ERROR converting string to IP address");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("ERROR connecting");

    // Send greeting
    write(sockfd, "+OK POP3 server ready\r\n", 17);

    // Username
    printf("Enter your username: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    write(sockfd, "USER ", 5);
    write(sockfd, buffer, strlen(buffer) + 1);

    // Password
    printf("Enter your password: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    write(sockfd, "PASS ", 5);
    write(sockfd, buffer, strlen(buffer) + 1);

    // Response handling
    recv(sockfd, buffer, sizeof(buffer), 0);
    if (strncmp(buffer, "+OK", 3) != 0) {
        fprintf(stderr, "Authentication failed\n");
        exit(1);
    }

    // List commands
    write(sockfd, "LIST\r\n", 6);

    // Receive and print message list
    while ((recv_size = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        printf("%s", buffer);
    }

    // Quit
    write(sockfd, "QUIT\r\n", 5);
    close(sockfd);
    return 0;
}