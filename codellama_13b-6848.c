//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: dynamic
// Building a SMTP Client example program in a dynamic style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>

#define PORT 25
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host> <message>\n", argv[0]);
        return 1;
    }

    char *host = argv[1];
    char *message = argv[2];

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    if (inet_pton(AF_INET, host, &server_address.sin_addr) <= 0) {
        printf("Invalid host: %s\n", host);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("connect");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, "HELO %s\r\n", host);
    send(sock, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, "MAIL FROM: %s\r\n", "sender@example.com");
    send(sock, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, "RCPT TO: %s\r\n", "receiver@example.com");
    send(sock, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, "%s\r\n", message);
    send(sock, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, ".\r\n");
    send(sock, buffer, strlen(buffer), 0);

    memset(buffer, 0, BUFFER_SIZE);
    sprintf(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    close(sock);

    return 0;
}