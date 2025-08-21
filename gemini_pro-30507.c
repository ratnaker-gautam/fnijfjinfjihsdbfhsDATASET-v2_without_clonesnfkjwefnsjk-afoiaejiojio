//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define POP3_PORT 110
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int sockfd;
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the USER command
    char buf[BUF_SIZE];
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the response
    memset(buf, 0, BUF_SIZE);
    if (recv(sockfd, buf, BUF_SIZE, 0) <= 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the PASS command
    memset(buf, 0, BUF_SIZE);
    sprintf(buf, "PASS %s\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the response
    memset(buf, 0, BUF_SIZE);
    if (recv(sockfd, buf, BUF_SIZE, 0) <= 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the LIST command
    memset(buf, 0, BUF_SIZE);
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the response
    memset(buf, 0, BUF_SIZE);
    if (recv(sockfd, buf, BUF_SIZE, 0) <= 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Parse the response
    char *ptr = buf;
    while (*ptr != '\0') {
        // Get the message number
        int msg_num;
        sscanf(ptr, "%d ", &msg_num);

        // Get the message size
        int msg_size;
        ptr = strchr(ptr, ' ');
        sscanf(ptr, "%d\r\n", &msg_size);

        // Print the message number and size
        printf("Message %d: %d bytes\n", msg_num, msg_size);

        // Move to the next message
        ptr = strchr(ptr, '\n') + 1;
    }

    // Send the QUIT command
    memset(buf, 0, BUF_SIZE);
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the response
    memset(buf, 0, BUF_SIZE);
    if (recv(sockfd, buf, BUF_SIZE, 0) <= 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}