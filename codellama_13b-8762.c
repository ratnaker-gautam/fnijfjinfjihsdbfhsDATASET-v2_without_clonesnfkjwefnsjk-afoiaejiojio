//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: real-life
// Building a SMTP Client example program in a real-life style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

// Struct to hold the SMTP client configuration
typedef struct {
    char *host;
    int port;
    char *username;
    char *password;
    char *from;
    char *to;
    char *subject;
    char *body;
} smtp_client_config;

// Function to send a message using the SMTP client
int send_message(smtp_client_config *config) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return -1;
    }

    // Connect to the SMTP server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(config->port),
        .sin_addr.s_addr = inet_addr(config->host)
    };
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return -1;
    }

    // Send the HELO/EHLO command
    char helo_command[100] = {0};
    sprintf(helo_command, "HELO %s\r\n", config->host);
    if (send(sock, helo_command, strlen(helo_command), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the AUTH command
    char auth_command[100] = {0};
    sprintf(auth_command, "AUTH LOGIN %s\r\n", config->username);
    if (send(sock, auth_command, strlen(auth_command), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the username
    char username[100] = {0};
    sprintf(username, "%s\r\n", config->username);
    if (send(sock, username, strlen(username), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the password
    char password[100] = {0};
    sprintf(password, "%s\r\n", config->password);
    if (send(sock, password, strlen(password), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the MAIL FROM command
    char mail_from_command[100] = {0};
    sprintf(mail_from_command, "MAIL FROM:<%s>\r\n", config->from);
    if (send(sock, mail_from_command, strlen(mail_from_command), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the RCPT TO command
    char rcpt_to_command[100] = {0};
    sprintf(rcpt_to_command, "RCPT TO:<%s>\r\n", config->to);
    if (send(sock, rcpt_to_command, strlen(rcpt_to_command), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the DATA command
    char data_command[100] = {0};
    sprintf(data_command, "DATA\r\n");
    if (send(sock, data_command, strlen(data_command), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the message body
    char message_body[100] = {0};
    sprintf(message_body, "%s\r\n.\r\n", config->body);
    if (send(sock, message_body, strlen(message_body), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Send the QUIT command
    char quit_command[100] = {0};
    sprintf(quit_command, "QUIT\r\n");
    if (send(sock, quit_command, strlen(quit_command), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    // Close the socket
    close(sock);

    return 0;
}

// Main function
int main() {
    // Initialize the configuration
    smtp_client_config config = {
        .host = "smtp.example.com",
        .port = 25,
        .username = "john.doe@example.com",
        .password = "password",
        .from = "john.doe@example.com",
        .to = "jane.doe@example.com",
        .subject = "Hello from SMTP client!",
        .body = "This is a test message from the SMTP client."
    };

    // Send the message
    if (send_message(&config) < 0) {
        perror("send_message() failed");
        return -1;
    }

    return 0;
}