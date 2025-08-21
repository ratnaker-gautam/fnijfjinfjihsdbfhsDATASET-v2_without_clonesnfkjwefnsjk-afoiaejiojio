//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: high level of detail
// imap_client.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 143
#define BUF_SIZE 1024

int main(int argc, char **argv) {
    int sock;
    struct sockaddr_in server_addr;
    char *host, *user, *pass;
    char buf[BUF_SIZE];

    if (argc != 4) {
        printf("Usage: %s <host> <user> <pass>\n", argv[0]);
        return 1;
    }

    host = argv[1];
    user = argv[2];
    pass = argv[3];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the username and password
    sprintf(buf, "USER %s\r\n", user);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }
    sprintf(buf, "PASS %s\r\n", pass);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the greeting message
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s\n", buf);

    // Send the STAT command
    sprintf(buf, "STAT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the STAT response
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s\n", buf);

    // Send the LIST command
    sprintf(buf, "LIST\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the LIST response
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s\n", buf);

    // Send the RETR command
    sprintf(buf, "RETR 1\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the RETR response
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s\n", buf);

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the QUIT response
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s\n", buf);

    close(sock);

    return 0;
}