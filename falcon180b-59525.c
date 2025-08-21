//Falcon-180B DATASET v1.0 Category: Email Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAXLINE 1024

#define PORT 25
#define SERVER "smtp.gmail.com"

int main() {

    int sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(2);
    }

    char buffer[MAXLINE];
    char *username = "your_username";
    char *password = "your_password";
    char *to = "recipient@example.com";
    char *subject = "Test email";
    char *message = "This is a test email sent from a C program.\n";

    sprintf(buffer, "HELO %s\r\n", SERVER);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "EHLO %s\r\n", SERVER);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "AUTH LOGIN\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "%s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "%s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "MAIL FROM: %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "RCPT TO: %s\r\n", to);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "Subject: %s\r\n", subject);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "MIME-Version: 1.0\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "Content-Type: text/plain; charset=UTF-8\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "Content-Transfer-Encoding: 7BIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "%s\r\n", message);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, ".\r\n");
    send(sock, buffer, strlen(buffer), 0);

    close(sock);

    return 0;
}