//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_LINE 1024

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sock, len;
    struct sockaddr_in server;
    char buffer[MAX_LINE];

    if (argc!= 4) {
        printf("Usage: %s <SMTP server> <username> <password>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        error("socket");

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1)
        error("connect");

    printf("Connected to %s\n", argv[1]);

    sprintf(buffer, "EHLO %s\r\n", argv[1]);
    send(sock, buffer, strlen(buffer), 0);

    len = recv(sock, buffer, MAX_LINE, 0);
    if (len <= 0)
        error("recv");

    printf("Server response: %s", buffer);

    sprintf(buffer, "AUTH LOGIN\r\n");
    send(sock, buffer, strlen(buffer), 0);

    len = recv(sock, buffer, MAX_LINE, 0);
    if (len <= 0)
        error("recv");

    printf("Server response: %s", buffer);

    sprintf(buffer, "%s\r\n", argv[2]);
    send(sock, buffer, strlen(buffer), 0);

    len = recv(sock, buffer, MAX_LINE, 0);
    if (len <= 0)
        error("recv");

    printf("Server response: %s", buffer);

    sprintf(buffer, "%s\r\n", argv[3]);
    send(sock, buffer, strlen(buffer), 0);

    len = recv(sock, buffer, MAX_LINE, 0);
    if (len <= 0)
        error("recv");

    printf("Server response: %s", buffer);

    close(sock);
    return 0;
}