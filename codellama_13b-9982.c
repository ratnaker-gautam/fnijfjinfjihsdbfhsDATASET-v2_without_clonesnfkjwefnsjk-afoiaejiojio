//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_BUFFER_SIZE 1024
#define MAX_COMMAND_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char *server_ip = "smtp.example.com";
    char *server_port = "25";
    char *from_email = "john.doe@example.com";
    char *to_email = "jane.doe@example.com";
    char *subject = "Hello from C!";
    char *message = "This is a test email sent using C.";

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        return -1;
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        return -1;
    }

    // Send the HELO command
    char helo_command[MAX_COMMAND_SIZE];
    snprintf(helo_command, MAX_COMMAND_SIZE, "HELO %s\r\n", server_ip);
    if (send(sock, helo_command, strlen(helo_command), 0) < 0) {
        perror("Failed to send HELO command");
        return -1;
    }

    // Receive the server response
    char server_response[MAX_BUFFER_SIZE];
    if (recv(sock, server_response, MAX_BUFFER_SIZE, 0) < 0) {
        perror("Failed to receive server response");
        return -1;
    }

    // Send the MAIL FROM command
    char mail_from_command[MAX_COMMAND_SIZE];
    snprintf(mail_from_command, MAX_COMMAND_SIZE, "MAIL FROM: %s\r\n", from_email);
    if (send(sock, mail_from_command, strlen(mail_from_command), 0) < 0) {
        perror("Failed to send MAIL FROM command");
        return -1;
    }

    // Send the RCPT TO command
    char rcpt_to_command[MAX_COMMAND_SIZE];
    snprintf(rcpt_to_command, MAX_COMMAND_SIZE, "RCPT TO: %s\r\n", to_email);
    if (send(sock, rcpt_to_command, strlen(rcpt_to_command), 0) < 0) {
        perror("Failed to send RCPT TO command");
        return -1;
    }

    // Send the DATA command
    char data_command[MAX_COMMAND_SIZE];
    snprintf(data_command, MAX_COMMAND_SIZE, "DATA\r\n");
    if (send(sock, data_command, strlen(data_command), 0) < 0) {
        perror("Failed to send DATA command");
        return -1;
    }

    // Send the email message
    char message_buffer[MAX_BUFFER_SIZE];
    snprintf(message_buffer, MAX_BUFFER_SIZE, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from_email, to_email, subject, message);
    if (send(sock, message_buffer, strlen(message_buffer), 0) < 0) {
        perror("Failed to send email message");
        return -1;
    }

    // Send the QUIT command
    char quit_command[MAX_COMMAND_SIZE];
    snprintf(quit_command, MAX_COMMAND_SIZE, "QUIT\r\n");
    if (send(sock, quit_command, strlen(quit_command), 0) < 0) {
        perror("Failed to send QUIT command");
        return -1;
    }

    // Close the socket
    close(sock);

    return 0;
}