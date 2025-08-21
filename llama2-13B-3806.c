//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/nameser.h>

#define PORT 25
#define MAX_MESSAGE_SIZE 512

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <host> <port> <from> <to>\n", argv[0]);
        return 1;
    }

    struct email email;
    email.from = argv[2];
    email.to = argv[3];
    email.subject = "Test Email";
    email.message = "This is a test email sent using the C email client.";

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    char buffer[MAX_MESSAGE_SIZE];
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", email.from);
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", email.to);
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, sizeof(buffer), "%s\r\n.", email.message);
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    close(sock);
    return 0;
}