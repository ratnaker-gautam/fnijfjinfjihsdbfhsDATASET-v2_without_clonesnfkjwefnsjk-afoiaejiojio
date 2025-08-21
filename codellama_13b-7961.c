//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define MAX_MSG_LEN 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    const char *server = argv[1];
    const char *username = argv[2];

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    char buf[MAX_MSG_LEN];
    ssize_t n;

    // Send the +OK greeting
    n = write(sock, "+OK POP3 server ready.\r\n", 21);
    if (n == -1) {
        perror("write");
        return 1;
    }

    // Send the username
    snprintf(buf, sizeof(buf), "USER %s\r\n", username);
    n = write(sock, buf, strlen(buf));
    if (n == -1) {
        perror("write");
        return 1;
    }

    // Send the password
    snprintf(buf, sizeof(buf), "PASS <password>\r\n");
    n = write(sock, buf, strlen(buf));
    if (n == -1) {
        perror("write");
        return 1;
    }

    // Send the STAT command
    n = write(sock, "STAT\r\n", 5);
    if (n == -1) {
        perror("write");
        return 1;
    }

    // Read the response
    n = read(sock, buf, sizeof(buf));
    if (n == -1) {
        perror("read");
        return 1;
    }

    // Parse the response
    int num_msgs, total_size;
    if (sscanf(buf, "+OK %d %d\r\n", &num_msgs, &total_size) != 2) {
        fprintf(stderr, "Error parsing response: %s\n", buf);
        return 1;
    }

    printf("Number of messages: %d\n", num_msgs);
    printf("Total size: %d\n", total_size);

    // Send the RETR command
    n = write(sock, "RETR 1\r\n", 6);
    if (n == -1) {
        perror("write");
        return 1;
    }

    // Read the response
    n = read(sock, buf, sizeof(buf));
    if (n == -1) {
        perror("read");
        return 1;
    }

    // Parse the response
    int msg_len;
    if (sscanf(buf, "+OK %d\r\n", &msg_len) != 1) {
        fprintf(stderr, "Error parsing response: %s\n", buf);
        return 1;
    }

    printf("Message length: %d\n", msg_len);

    // Read the message
    n = read(sock, buf, msg_len);
    if (n == -1) {
        perror("read");
        return 1;
    }

    printf("Message: %s\n", buf);

    // Send the QUIT command
    n = write(sock, "QUIT\r\n", 5);
    if (n == -1) {
        perror("write");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}