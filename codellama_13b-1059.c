//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: single-threaded
/*
 * pop3_client.c
 *
 * A simple POP3 client program that fetches messages from a POP3 server.
 */

#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>
#include <stdlib.h>
#include <netdb.h>

#define POP3_PORT 110
#define MAX_MSG_LEN 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    int sock, n, i;
    char buf[MAX_MSG_LEN], username[MAX_MSG_LEN], password[MAX_MSG_LEN];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <host> [username] [password]\n", argv[0]);
        return 1;
    }

    /* Create a socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    /* Initialize server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    /* Connect to server */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    /* Read server greeting */
    n = read(sock, buf, MAX_MSG_LEN);
    if (n < 0) {
        perror("read");
        return 1;
    }

    /* Send username and password */
    if (argc > 2) {
        strcpy(username, argv[2]);
        strcpy(password, argv[3]);
        sprintf(buf, "USER %s\r\n", username);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            return 1;
        }
        memset(buf, 0, MAX_MSG_LEN);
        n = read(sock, buf, MAX_MSG_LEN);
        if (n < 0) {
            perror("read");
            return 1;
        }
        sprintf(buf, "PASS %s\r\n", password);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            return 1;
        }
        memset(buf, 0, MAX_MSG_LEN);
        n = read(sock, buf, MAX_MSG_LEN);
        if (n < 0) {
            perror("read");
            return 1;
        }
    }

    /* Send STAT command */
    sprintf(buf, "STAT\r\n");
    if (write(sock, buf, strlen(buf)) < 0) {
        perror("write");
        return 1;
    }
    memset(buf, 0, MAX_MSG_LEN);
    n = read(sock, buf, MAX_MSG_LEN);
    if (n < 0) {
        perror("read");
        return 1;
    }

    /* Parse STAT response */
    if (sscanf(buf, "+OK %d %d", &i, &n) != 2) {
        fprintf(stderr, "Invalid STAT response: %s\n", buf);
        return 1;
    }

    /* Send RETR commands for each message */
    for (i = 1; i <= n; i++) {
        sprintf(buf, "RETR %d\r\n", i);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            return 1;
        }
        memset(buf, 0, MAX_MSG_LEN);
        n = read(sock, buf, MAX_MSG_LEN);
        if (n < 0) {
            perror("read");
            return 1;
        }
        /* Process message here */
    }

    /* Send QUIT command */
    sprintf(buf, "QUIT\r\n");
    if (write(sock, buf, strlen(buf)) < 0) {
        perror("write");
        return 1;
    }

    /* Close socket */
    close(sock);

    return 0;
}