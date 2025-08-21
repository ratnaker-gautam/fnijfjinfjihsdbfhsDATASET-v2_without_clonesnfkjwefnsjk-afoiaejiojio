//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server IP address> <username>\n", argv[0]);
        exit(1);
    }

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Read the welcome message from the server
    char buf[1024];
    int n;
    if ((n = read(sockfd, buf, sizeof(buf) - 1)) < 0) {
        perror("read");
        exit(1);
    }
    buf[n] = '\0';
    printf("%s\n", buf);

    // Send the username to the server
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }

    // Read the response from the server
    if ((n = read(sockfd, buf, sizeof(buf) - 1)) < 0) {
        perror("read");
        exit(1);
    }
    buf[n] = '\0';
    printf("%s\n", buf);

    // Send the password to the server
    sprintf(buf, "PASS %s\r\n", argv[3]);
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }

    // Read the response from the server
    if ((n = read(sockfd, buf, sizeof(buf) - 1)) < 0) {
        perror("read");
        exit(1);
    }
    buf[n] = '\0';
    printf("%s\n", buf);

    // List the messages on the server
    sprintf(buf, "LIST\r\n");
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }

    // Read the response from the server
    if ((n = read(sockfd, buf, sizeof(buf) - 1)) < 0) {
        perror("read");
        exit(1);
    }
    buf[n] = '\0';
    printf("%s\n", buf);

    // Retrieve the first message
    sprintf(buf, "RETR 1\r\n");
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }

    // Read the response from the server
    if ((n = read(sockfd, buf, sizeof(buf) - 1)) < 0) {
        perror("read");
        exit(1);
    }
    buf[n] = '\0';
    printf("%s\n", buf);

    // Quit the server
    sprintf(buf, "QUIT\r\n");
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}