//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define BRAVE_MAIL_PORT 8080

typedef struct {
    char *name;
    char *email;
    char *message;
} brave_mail_t;

int brave_mail_send( brave_mail_t *mail ) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0) {
        perror("socket failed");
        return 0;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(BRAVE_MAIL_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if(connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(sock);
        return 0;
    }

    char *message = mail->message;
    int len = strlen(message);
    send(sock, message, len, 0);

    close(sock);
    return 1;
}

int main() {
    brave_mail_t mail = {
        .name = "Alice",
        .email = "alice@example.com",
        .message = "Hello, brave world!"
    };

    if(brave_mail_send(&mail) == 0) {
        printf("Mail sent successfully!\n");
    } else {
        printf("Mail sending failed...\n");
    }

    return 0;
}