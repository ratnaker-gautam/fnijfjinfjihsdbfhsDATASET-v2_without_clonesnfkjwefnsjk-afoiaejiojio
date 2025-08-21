//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "smtp.example.com" // Replace with your SMTP server
#define PORT 587                    // Common SMTP port
#define BUF_SIZE 1024               // Buffer size for data

// Function prototypes
void handle_error(const char *msg);
int connect_to_smtp_server(const char *server, int port);
void send_smtp_command(int sock, const char *command);
void send_email(int sock, const char *from, const char *to, const char *subject, const char *body);
void close_connection(int sock);

int main() {
    int sock = connect_to_smtp_server(SERVER, PORT);
    char from[50], to[50], subject[100], body[500];
    
    // Gathering email information
    printf("Enter From Address: ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0; // Remove newline character

    printf("Enter To Address: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter Email Subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter Email Body:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove newline character

    // Sending email
    send_email(sock, from, to, subject, body);

    // Closing the connection
    close_connection(sock);
    return 0;
}

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int connect_to_smtp_server(const char *server, int port) {
    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        handle_error("Socket creation failed");

    // Configure server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0)
        handle_error("Invalid address or address not supported");

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        handle_error("Connection to SMTP server failed");

    return sock;
}

void send_smtp_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
    send(sock, "\r\n", 2, 0); // SMTP commands end with CRLF

    char buffer[BUF_SIZE] = {0};
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

void send_email(int sock, const char *from, const char *to, const char *subject, const char *body) {
    send_smtp_command(sock, "HELO localhost");
    send_smtp_command(sock, "MAIL FROM: <from@example.com>"); // Replace with valid from address
    send_smtp_command(sock, "RCPT TO: <to@example.com>");     // Replace with valid to address
    send_smtp_command(sock, "DATA");

    char email[BUF_SIZE];
    snprintf(email, sizeof(email), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.", from, to, subject, body);
    send(sock, email, strlen(email), 0);

    // Ending the DATA command
    printf("Email sent: \n%s\n", email);
    send_smtp_command(sock, ".");
}

void close_connection(int sock) {
    send_smtp_command(sock, "QUIT");
    close(sock);
}