//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/nameser.h>

#define PORT 25
#define HOST "smtp.gmail.com"

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

void send_email(struct email *email) {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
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

    char *message = email->message;
    char *from = email->from;
    char *to = email->to;
    char *subject = email->subject;

    send(sock, message, strlen(message), 0);

    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    printf("%s\n", buffer);

    close(sock);
}

int main() {
    struct email email;
    email.from = "john@example.com";
    email.to = "jane@example.com";
    email.subject = "Hello World!";
    email.message = "This is the first email sent by our C program.";

    send_email(&email);

    return 0;
}