//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 25

void send_email(int sock) {
    char buffer[BUFFER_SIZE];
    char *email = "example@example.com";
    char *subject = "Test Email";
    char *body = "Hello, world!\n";

    sprintf(buffer, "HELO localhost\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "MAIL FROM:<%s>\r\n", email);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "RCPT TO:<%s>\r\n", email);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "Subject: %s\r\n", subject);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "%s\r\n.\r\n", body);
    send(sock, buffer, strlen(buffer), 0);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;

    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    send_email(sock);

    close(sock);
    return 0;
}