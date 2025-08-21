//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 25
#define HOST "smtp.gmail.com"

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

void send_email(struct email *email) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    char buffer[1024];
    sprintf(buffer, "HELO client%d\r\n", getpid());
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "MAIL FROM:<%s>\r\n", email->from);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "RCPT TO:<%s>\r\n", email->to);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    send(sock, email->message, strlen(email->message), 0);

    sprintf(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    close(sock);
}

int main() {
    struct email email = {
        .from = "youremail@example.com",
        .to = "theiremail@example.com",
        .subject = "Hello World!",
        .message = "This is the first email sent using C."
    };

    send_email(&email);

    return 0;
}