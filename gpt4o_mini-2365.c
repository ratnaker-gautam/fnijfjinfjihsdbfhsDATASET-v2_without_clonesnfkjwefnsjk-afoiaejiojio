//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void send_command(int socket, const char *cmd) {
    send(socket, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(socket, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connect to SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Get the server response
    send_command(sock, "HELO local.domain\r\n");

    // Specify the sender
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sock, command);

    // Specify the recipient
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sock, command);

    // Initiate the DATA command
    send_command(sock, "DATA\r\n");

    // Specify email headers and body
    snprintf(command, sizeof(command), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sock, command, strlen(command), 0);

    // Get the final response from the server
    recv(sock, command, BUFFER_SIZE - 1, 0);
    printf("%s", command);

    // Closing the connection
    send_command(sock, "QUIT\r\n");
    close(sock);
}

int main() {
    // Display a cheery greeting from the Mystic SMTP Client
    printf("Welcome to the Mystic SMTP Client!\n");
    printf("======== Magical Email Sending ========\n");

    // Define the SMTP server and email details
    const char *smtp_server = "192.0.2.0"; // Replace with your SMTP server
    const char *from_email = "you@example.com";
    const char *to_email = "friend@example.com";
    const char *subject = "Greetings from Above";
    const char *body = "Dear Friend,\n\nHope this message finds you well!\n\nBest,\nYour Mystic SMTP Client";

    // Send the email
    send_email(smtp_server, from_email, to_email, subject, body);

    printf("Email Sent Successfully!\n");
    return 0;
}