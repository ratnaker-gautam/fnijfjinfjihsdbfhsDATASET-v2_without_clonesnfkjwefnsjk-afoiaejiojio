//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    const char *server = argv[1];
    const char *username = argv[2];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Receive the welcome message
    char buf[1024];
    int n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the username
    sprintf(buf, "USER %s\r\n", username);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the password prompt
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the password
    const char *password = "mypassword";
    sprintf(buf, "PASS %s\r\n", password);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the STAT command response
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the LIST command
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the LIST command response
    while ((n = recv(sockfd, buf, sizeof(buf), 0)) > 0) {
        printf("%s", buf);
    }
    if (n == -1) {
        perror("recv");
        return 1;
    }

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}