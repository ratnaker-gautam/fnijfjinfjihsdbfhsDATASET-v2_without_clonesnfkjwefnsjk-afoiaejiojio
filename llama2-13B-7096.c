//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LINE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

void connect_to_server(int sock) {
    char buffer[MAX_LINE];
    send(sock, "HELO client\r\n", 8, 0);
    recv(sock, buffer, MAX_LINE, 0);
    printf("Server: %s\n", buffer);
}

void send_email(int sock, struct email *email) {
    char buffer[MAX_LINE];
    sprintf(buffer, "MAIL FROM:<%s>\r\n", email->from);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "RCPT TO:<%s>\r\n", email->to);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);
    printf("Sending email...\n");
    write(sock, email->message, strlen(email->message));
    printf("Email sent successfully\n");
    sprintf(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);
}

int main() {
    int sock;
    struct email email;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    email.from = "user@example.com";
    email.to = "recipient@example.com";
    email.subject = "Test email";
    email.message = "This is a test email sent using C.";

    connect_to_server(sock);
    send_email(sock, &email);

    close(sock);
    return 0;
}