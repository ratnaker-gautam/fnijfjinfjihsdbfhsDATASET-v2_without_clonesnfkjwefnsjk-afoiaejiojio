//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 25

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sock, const char *cmd) {
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        error("Error sending command");
    }
}

void read_response(int sock) {
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // ensure null-termination
    printf("%s", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char command[BUFFER_SIZE];
    char email[BUFFER_SIZE], subject[BUFFER_SIZE], body[BUFFER_SIZE];
    char from[BUFFER_SIZE], to[BUFFER_SIZE];

    // Setup server address
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your SMTP server IP
    
    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Could not create socket");
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Connection failed");
    }

    // Read welcome message
    read_response(sock);

    // Get user email input
    printf("Enter your email (FROM): ");
    fgets(from, BUFFER_SIZE, stdin);
    strtok(from, "\n"); // Remove newline character

    printf("Enter recipient email (TO): ");
    fgets(to, BUFFER_SIZE, stdin);
    strtok(to, "\n"); // Remove newline character

    printf("Enter email subject: ");
    fgets(subject, BUFFER_SIZE, stdin);
    strtok(subject, "\n"); // Remove newline character

    printf("Enter email body:\n");
    fgets(body, BUFFER_SIZE, stdin);
    strtok(body, "\n"); // Remove newline character

    // Send HELO command
    sprintf(command, "HELO localhost\r\n");
    send_command(sock, command);
    read_response(sock);

    // Send MAIL FROM command
    sprintf(command, "MAIL FROM:<%s>\r\n", from);
    send_command(sock, command);
    read_response(sock);

    // Send RCPT TO command
    sprintf(command, "RCPT TO:<%s>\r\n", to);
    send_command(sock, command);
    read_response(sock);

    // Send DATA command
    send_command(sock, "DATA\r\n");
    read_response(sock);

    // Send email headers and body
    fprintf(sock, "From: %s\r\n", from);
    fprintf(sock, "To: %s\r\n", to);
    fprintf(sock, "Subject: %s\r\n", subject);
    fprintf(sock, "\r\n%s\r\n", body);
    fprintf(sock, ".\r\n"); // End of data
    read_response(sock);

    // Send QUIT command
    send_command(sock, "QUIT\r\n");
    read_response(sock);

    // Close socket
    close(sock);

    return 0;
}