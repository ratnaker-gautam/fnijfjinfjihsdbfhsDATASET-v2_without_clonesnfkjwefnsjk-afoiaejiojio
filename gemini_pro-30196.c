//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the POP3 server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the welcome message
    char buf[1024];
    int n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    // Authenticate with the server
    char username[] = "user";
    char password[] = "pass";

    sprintf(buf, "USER %s\r\n", username);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    sprintf(buf, "PASS %s\r\n", password);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    // List the messages
    if (send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    // Retrieve a message
    if (send(sockfd, "RETR 1\r\n", strlen("RETR 1\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    // Delete the message
    if (send(sockfd, "DELE 1\r\n", strlen("DELE 1\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    // Quit the server
    if (send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("POP3 server: %s", buf);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}