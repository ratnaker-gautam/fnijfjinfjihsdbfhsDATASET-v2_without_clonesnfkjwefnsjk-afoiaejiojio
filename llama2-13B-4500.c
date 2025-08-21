//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LENGTH 512

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct email email;
    printf("Enter recipient's email: ");
    scanf("%s", email.to);
    printf("Enter subject: ");
    scanf("%s", email.subject);
    printf("Enter message: ");
    gets_pointer(email.message);

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(1);
    }

    send(sock, email.message, strlen(email.message), 0);

    char buffer[MAX_LENGTH];
    recv(sock, buffer, MAX_LENGTH, 0);
    printf("Received message: %s\n", buffer);

    close(sock);
    return 0;
}

void gets_pointer(char *s) {
    fgets(s, MAX_LENGTH, stdin);
    s[strcspn(s, "\n")] = 0;
}