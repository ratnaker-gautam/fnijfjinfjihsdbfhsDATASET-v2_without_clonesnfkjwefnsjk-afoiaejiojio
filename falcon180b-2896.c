//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER "smtp.gmail.com"
#define PORT 587
#define USER "your_email_address"
#define PASSWORD "your_email_password"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char message[1000];
    char response[1000];
    char *ptr;
    int n;
    int len;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    send(sock, "HELO\r\n", strlen("HELO\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    send(sock, "EHLO\r\n", strlen("EHLO\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    send(sock, "AUTH LOGIN\r\n", strlen("AUTH LOGIN\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    sprintf(message, "%s\r\n", USER);
    send(sock, message, strlen(message), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    sprintf(message, "%s\r\n", PASSWORD);
    send(sock, message, strlen(message), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    send(sock, "MAIL FROM:<your_email_address>\r\n", strlen("MAIL FROM:<your_email_address>\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    send(sock, "RCPT TO:<recipient_email_address>\r\n", strlen("RCPT TO:<recipient_email_address>\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    send(sock, "DATA\r\n", strlen("DATA\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    sprintf(message, "Subject: Test\r\n\r\nHello, World!\r\n");
    send(sock, message, strlen(message), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sock, response, 1000, 0);
    printf("Response: %s", response);

    close(sock);

    return 0;
}