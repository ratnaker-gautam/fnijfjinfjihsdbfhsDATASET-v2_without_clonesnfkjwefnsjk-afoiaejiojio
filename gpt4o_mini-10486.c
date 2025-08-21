//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void send_command(int socket, const char *command, char *response) {
    send(socket, command, strlen(command), 0);
    recv(socket, response, BUFFER_SIZE, 0);
}

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server address setup
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connect to SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Receive server response
    recv(sock, response, BUFFER_SIZE, 0);
    printf("Server: %s", response);

    // Send HELO command
    send_command(sock, "HELO localhost\r\n", response);
    printf("Server: %s", response);

    // Send MAIL FROM command
    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM: <%s>\r\n", from);
    send_command(sock, mail_from, response);
    printf("Server: %s", response);

    // Send RCPT TO command
    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO: <%s>\r\n", to);
    send_command(sock, rcpt_to, response);
    printf("Server: %s", response);

    // Send DATA command
    send_command(sock, "DATA\r\n", response);
    printf("Server: %s", response);
    
    // Send email headers and body
    char data[BUFFER_SIZE];
    snprintf(data, sizeof(data), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send_command(sock, data, response);
    printf("Server: %s", response);

    // Send QUIT command
    send_command(sock, "QUIT\r\n", response);
    printf("Server: %s", response);

    // Close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <smtp_server> <from_email> <to_email> <subject> <body>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *smtp_server = argv[1];
    const char *from_email = argv[2];
    const char *to_email = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    send_email(smtp_server, from_email, to_email, subject, body);

    return EXIT_SUCCESS;
}