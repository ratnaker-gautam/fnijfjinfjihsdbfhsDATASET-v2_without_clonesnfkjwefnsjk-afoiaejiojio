//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_EMAIL_SIZE 1024
#define MAX_USERNAME_SIZE 64
#define MAX_PASSWORD_SIZE 64

struct email {
    char from[MAX_USERNAME_SIZE];
    char to[MAX_USERNAME_SIZE];
    char subject[MAX_USERNAME_SIZE];
    char message[MAX_EMAIL_SIZE];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct email email;
    printf("Enter sender's email: ");
    fgets(email.from, MAX_USERNAME_SIZE, stdin);
    email.from[strcspn(email.from, "\n")] = 0;

    printf("Enter recipient's email: ");
    fgets(email.to, MAX_USERNAME_SIZE, stdin);
    email.to[strcspn(email.to, "\n")] = 0;

    printf("Enter subject: ");
    fgets(email.subject, MAX_USERNAME_SIZE, stdin);
    email.subject[strcspn(email.subject, "\n")] = 0;

    printf("Enter message: ");
    fgets(email.message, MAX_EMAIL_SIZE, stdin);
    email.message[strcspn(email.message, "\n")] = 0;

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    send(sock, email.message, strlen(email.message), 0);

    char buffer[MAX_EMAIL_SIZE];
    recv(sock, buffer, MAX_EMAIL_SIZE, 0);

    printf("Received message: %s\n", buffer);

    close(sock);
    return 0;
}