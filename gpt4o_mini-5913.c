//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int socket, const char *command, char *response, size_t response_size) {
    send(socket, command, strlen(command), 0);
    recv(socket, response, response_size - 1, 0);
    response[response_size - 1] = '\0'; // Null-terminate the response
    printf("Response: %s", response);
}

void smtp_send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int socket_desc;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        perror("Could not create socket");
        return;
    }

    server.sin_addr.s_addr = inet_addr(smtp_server);
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);

    // Connect to the SMTP server
    if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        return;
    }

    // Receive the server response
    recv(socket_desc, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null-terminate the response
    printf("Response: %s", buffer);

    // HELO Command
    send_command(socket_desc, "HELO localhost\r\n", buffer, sizeof(buffer));

    // Mail from
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(socket_desc, command, buffer, sizeof(buffer));

    // Rcpt to
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(socket_desc, command, buffer, sizeof(buffer));

    // Data Command
    send_command(socket_desc, "DATA\r\n", buffer, sizeof(buffer));

    // Email content
    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(socket_desc, command, buffer, sizeof(buffer));

    // Quit command
    send_command(socket_desc, "QUIT\r\n", buffer, sizeof(buffer));

    // Clean up
    close(socket_desc);
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        fprintf(stderr, "Usage: %s <SMTP_server> <from> <to> <subject> <body>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *smtp_server = argv[1];
    const char *from = argv[2];
    const char *to = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    smtp_send_email(smtp_server, from, to, subject, body);

    return EXIT_SUCCESS;
}