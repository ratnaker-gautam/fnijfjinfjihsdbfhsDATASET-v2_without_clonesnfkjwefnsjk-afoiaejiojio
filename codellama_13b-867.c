//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: happy
/*
 * Building a SMTP Client in C
 * Happy Style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_LINE 1024
#define MAX_BUF 4096

int main(int argc, char *argv[]) {
    int sock, n, i;
    struct sockaddr_in server;
    char buffer[MAX_BUF];
    char *message = "Hello, World!";

    if (argc != 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return 1;
    }

    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        return 1;
    }

    n = write(sock, message, strlen(message));
    if (n < 0) {
        perror("write");
        return 1;
    }

    n = read(sock, buffer, MAX_BUF);
    if (n < 0) {
        perror("read");
        return 1;
    }

    buffer[n] = '\0';
    printf("Received: %s\n", buffer);

    close(sock);

    return 0;
}