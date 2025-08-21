//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define POP3_PORT 110
#define MAX_RESPONSE_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <username>\n", argv[0]);
        return 1;
    }

    char *host = argv[1];
    char *username = argv[2];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    char response[MAX_RESPONSE_SIZE];
    if (recv(sock, response, MAX_RESPONSE_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("+OK POP3 server ready\n");

    char command[MAX_RESPONSE_SIZE];
    sprintf(command, "USER %s\n", username);
    if (send(sock, command, strlen(command), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, response, MAX_RESPONSE_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("+OK username accepted\n");

    sprintf(command, "PASS <password>\n");
    if (send(sock, command, strlen(command), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, response, MAX_RESPONSE_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("+OK password accepted\n");

    sprintf(command, "STAT\n");
    if (send(sock, command, strlen(command), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, response, MAX_RESPONSE_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("+OK %s\n", response);

    sprintf(command, "RETR 1\n");
    if (send(sock, command, strlen(command), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, response, MAX_RESPONSE_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("+OK %s\n", response);

    sprintf(command, "QUIT\n");
    if (send(sock, command, strlen(command), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, response, MAX_RESPONSE_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("+OK %s\n", response);

    close(sock);

    return 0;
}