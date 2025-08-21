//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: shape shifting
// POP3 Client in a Shape-Shifting Style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define POP3_CMD_USER "USER"
#define POP3_CMD_PASS "PASS"
#define POP3_CMD_STAT "STAT"
#define POP3_CMD_LIST "LIST"
#define POP3_CMD_RETR "RETR"
#define POP3_CMD_DELE "DELE"
#define POP3_CMD_QUIT "QUIT"

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Initialize server address
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton() failed\n");
        return 1;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect() failed");
        return 1;
    }

    // Send USER command
    char buf[1024];
    sprintf(buf, "%s %s\r\n", POP3_CMD_USER, argv[2]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Send PASS command
    sprintf(buf, "%s %s\r\n", POP3_CMD_PASS, argv[2]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Send STAT command
    sprintf(buf, "%s\r\n", POP3_CMD_STAT);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Send LIST command
    sprintf(buf, "%s\r\n", POP3_CMD_LIST);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Send RETR command
    sprintf(buf, "%s 1\r\n", POP3_CMD_RETR);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Send DELE command
    sprintf(buf, "%s 1\r\n", POP3_CMD_DELE);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Send QUIT command
    sprintf(buf, "%s\r\n", POP3_CMD_QUIT);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive server response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv() failed");
        return 1;
    }
    printf("Server response: %s\n", buf);

    // Close socket
    close(sock);

    return 0;
}