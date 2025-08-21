//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, n;
    char buf[BUF_SIZE];
    struct sockaddr_in server_addr;
    char *host = "pop3.example.com";
    char *user = "myusername";
    char *pass = "mypassword";

    /* Create a socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    /* Set up server address */
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(host);
    memset(&(server_addr.sin_zero), 0, 8);

    /* Connect to server */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    /* Send USER command */
    n = snprintf(buf, BUF_SIZE, "USER %s\r\n", user);
    if (send(sock, buf, n, 0) < 0) {
        perror("send");
        exit(1);
    }

    /* Send PASS command */
    n = snprintf(buf, BUF_SIZE, "PASS %s\r\n", pass);
    if (send(sock, buf, n, 0) < 0) {
        perror("send");
        exit(1);
    }

    /* Send STAT command */
    n = snprintf(buf, BUF_SIZE, "STAT\r\n");
    if (send(sock, buf, n, 0) < 0) {
        perror("send");
        exit(1);
    }

    /* Receive response */
    n = recv(sock, buf, BUF_SIZE, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }
    printf("%.*s", n, buf);

    /* Close socket */
    close(sock);

    return 0;
}