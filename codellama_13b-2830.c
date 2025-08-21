//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: automated
/*
 * SMTP Client example program
 *
 * This program demonstrates how to send an email using the SMTP protocol.
 * It uses the `sendmail` function to send an email to a specified recipient.
 *
 * Usage:
 *     ./smtp_client <recipient> <subject> <message>
 *
 * Example:
 *     ./smtp_client user@example.com "Hello, World!" "This is a test email."
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 4) {
        printf("Usage: %s <recipient> <subject> <message>\n", argv[0]);
        return 1;
    }

    // Get the recipient, subject, and message from the command line arguments
    char *recipient = argv[1];
    char *subject = argv[2];
    char *message = argv[3];

    // Create a socket for the connection
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set the address and port number for the SMTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("smtp.example.com");

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the HELO command to the SMTP server
    char helo_cmd[MAX_LINE_LENGTH];
    snprintf(helo_cmd, MAX_LINE_LENGTH, "HELO %s\r\n", "example.com");
    if (send(sock, helo_cmd, strlen(helo_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the MAIL FROM command to the SMTP server
    char mail_from_cmd[MAX_LINE_LENGTH];
    snprintf(mail_from_cmd, MAX_LINE_LENGTH, "MAIL FROM:<%s>\r\n", "example@example.com");
    if (send(sock, mail_from_cmd, strlen(mail_from_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the RCPT TO command to the SMTP server
    char rcpt_to_cmd[MAX_LINE_LENGTH];
    snprintf(rcpt_to_cmd, MAX_LINE_LENGTH, "RCPT TO:<%s>\r\n", recipient);
    if (send(sock, rcpt_to_cmd, strlen(rcpt_to_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the DATA command to the SMTP server
    char data_cmd[MAX_LINE_LENGTH];
    snprintf(data_cmd, MAX_LINE_LENGTH, "DATA\r\n");
    if (send(sock, data_cmd, strlen(data_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the message to the SMTP server
    char message_cmd[MAX_LINE_LENGTH];
    snprintf(message_cmd, MAX_LINE_LENGTH, "%s\r\n", message);
    if (send(sock, message_cmd, strlen(message_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the QUIT command to the SMTP server
    char quit_cmd[MAX_LINE_LENGTH];
    snprintf(quit_cmd, MAX_LINE_LENGTH, "QUIT\r\n");
    if (send(sock, quit_cmd, strlen(quit_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}