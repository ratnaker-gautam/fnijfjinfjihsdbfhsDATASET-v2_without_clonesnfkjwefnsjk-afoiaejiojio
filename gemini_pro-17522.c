//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: invasive
#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define POP3_PORT 110
#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    // Define the socket for the POP3 connection.
    int sockfd;

    // Connect to the POP3 server.
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid server address: %s\n", argv[1]);
        return 1;
    }
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        return 1;
    }
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 1;
    }

    // Read the POP3 server's welcome message.
    char buf[MAX_BUF_SIZE];
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) <= 0) {
        perror("recv() failed");
        return 1;
    }
    printf("%s", buf);

    // Send the USER command to the POP3 server.
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) <= 0) {
        perror("send() failed");
        return 1;
    }

    // Read the POP3 server's response to the USER command.
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) <= 0) {
        perror("recv() failed");
        return 1;
    }
    printf("%s", buf);

    // Send the PASS command to the POP3 server.
    sprintf(buf, "PASS %s\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) <= 0) {
        perror("send() failed");
        return 1;
    }

    // Read the POP3 server's response to the PASS command.
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) <= 0) {
        perror("recv() failed");
        return 1;
    }
    printf("%s", buf);

    // Send the LIST command to the POP3 server.
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) <= 0) {
        perror("send() failed");
        return 1;
    }

    // Read the POP3 server's response to the LIST command.
    while (recv(sockfd, buf, MAX_BUF_SIZE, 0) > 0) {
        printf("%s", buf);
    }

    // Send the QUIT command to the POP3 server.
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) <= 0) {
        perror("send() failed");
        return 1;
    }

    // Read the POP3 server's response to the QUIT command.
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) <= 0) {
        perror("recv() failed");
        return 1;
    }
    printf("%s", buf);

    // Close the socket.
    close(sockfd);

    return 0;
}