//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define PORT 25
#define MAX_BUFFER_SIZE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

void send_email(struct email *email) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    char buffer[MAX_BUFFER_SIZE];
    char *ptr = buffer;
    *ptr++ = 'E';
    *ptr++ = 'M';
    *ptr++ = 'A';
    *ptr++ = 'I';
    *ptr++ = 'L';
    *ptr++ = ' ';
    strcpy(ptr, email->from);
    ptr += strlen(email->from) + 1;
    *ptr++ = ' ';
    strcpy(ptr, email->to);
    ptr += strlen(email->to) + 1;
    *ptr++ = ' ';
    strcpy(ptr, email->subject);
    ptr += strlen(email->subject) + 1;
    *ptr++ = ' ';
    strcpy(ptr, email->message);
    ptr += strlen(email->message) + 1;
    send(sock, buffer, ptr - buffer, 0);
    close(sock);
}

int main() {
    struct email email = {
        .from = "john@example.com",
        .to = "jane@example.com",
        .subject = "Hello from C!",
        .message = "This is the first email sent from C."
    };

    send_email(&email);

    return 0;
}