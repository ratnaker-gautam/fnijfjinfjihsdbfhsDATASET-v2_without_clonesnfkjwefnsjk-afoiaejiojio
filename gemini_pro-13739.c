//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define MAX_LINE_LENGTH 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server_ip> <username>\n", argv[0]);
        exit(1);
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error("socket");
    }

    // Connect to the server
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        error("inet_pton");
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        error("connect");
    }

    // Send the USER command
    char buf[MAX_LINE_LENGTH];
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        error("send");
    }

    // Receive the response from the server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        error("recv");
    }

    // Check if the server is ready for the next command
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        exit(1);
    }

    // Send the PASS command
    sprintf(buf, "PASS %s\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        error("send");
    }

    // Receive the response from the server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        error("recv");
    }

    // Check if the server is ready for the next command
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        exit(1);
    }

    // Send the STAT command
    if (send(sockfd, "STAT\r\n", 6, 0) == -1) {
        error("send");
    }

    // Receive the response from the server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        error("recv");
    }

    // Check if the server is ready for the next command
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        exit(1);
    }

    // Print the number of messages and the size of the mailbox
    int num_messages, mailbox_size;
    sscanf(buf, "+OK %d %d", &num_messages, &mailbox_size);
    printf("Number of messages: %d\n", num_messages);
    printf("Mailbox size: %d\n", mailbox_size);

    // Send the LIST command
    if (send(sockfd, "LIST\r\n", 6, 0) == -1) {
        error("send");
    }

    // Receive the response from the server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        error("recv");
    }

    // Check if the server is ready for the next command
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        exit(1);
    }

    // Print the list of messages
    int i;
    for (i = 0; i < num_messages; i++) {
        if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
            error("recv");
        }

        printf("%s", buf);
    }

    // Send the QUIT command
    if (send(sockfd, "QUIT\r\n", 6, 0) == -1) {
        error("send");
    }

    // Close the socket
    close(sockfd);

    return 0;
}