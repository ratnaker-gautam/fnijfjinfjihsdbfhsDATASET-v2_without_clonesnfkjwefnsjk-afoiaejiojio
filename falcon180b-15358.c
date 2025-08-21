//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>

#define MAX_BUFF 1024

// Function to send email
void send_email(int sock, char* to, char* subject, char* body) {
    char buff[MAX_BUFF];
    sprintf(buff, "MAIL FROM:<sender@example.com>\r\n");
    send(sock, buff, strlen(buff), 0);

    sprintf(buff, "RCPT TO:<%s>\r\n", to);
    send(sock, buff, strlen(buff), 0);

    sprintf(buff, "DATA\r\n");
    send(sock, buff, strlen(buff), 0);

    sprintf(buff, "Subject: %s\r\n", subject);
    send(sock, buff, strlen(buff), 0);

    sprintf(buff, "\r\n%s", body);
    send(sock, buff, strlen(buff), 0);

    sprintf(buff, ".\r\n");
    send(sock, buff, strlen(buff), 0);
}

// Function to connect to SMTP server
int connect_to_server(char* hostname, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        printf("Invalid hostname\n");
        close(sock);
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return -1;
    }

    return sock;
}

int main() {
    char* hostname = "smtp.example.com";
    int port = 587;
    int sock = connect_to_server(hostname, port);

    if (sock == -1) {
        return 1;
    }

    char* to = "recipient@example.com";
    char* subject = "Test email";
    char* body = "This is a test email sent using SMTP client.";

    send_email(sock, to, subject, body);

    close(sock);

    return 0;
}