//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE_LENGTH 512
#define MAX_EMAIL_LENGTH 1024

typedef struct {
    char *name;
    char *email;
} user_t;

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(25),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        return 1;
    }

    char buffer[MAX_LINE_LENGTH];
    printf("Hello, enter your email address to send a mail: ");
    fgets(buffer, MAX_LINE_LENGTH, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // remove newline

    user_t user = {
        .name = buffer,
        .email = buffer
    };

    // send email
    char *email_message = "Hello, this is a email from the creative email client!";
    send(sock, email_message, strlen(email_message), 0);

    // receive email
    char *email = malloc(MAX_EMAIL_LENGTH);
    recv(sock, email, MAX_EMAIL_LENGTH, 0);

    printf("Received email from %s: %s\n", user.name, email);

    free(email);

    close(sock);

    return 0;
}