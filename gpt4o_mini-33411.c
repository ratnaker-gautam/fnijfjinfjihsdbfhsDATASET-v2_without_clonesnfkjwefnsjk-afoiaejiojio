//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 25
#define BUFFER_SIZE 1024

// Function prototypes
void send_command(int sock, const char *command, const char *expected_response);
void send_email(int sock, const char *from, const char *to, const char *subject, const char *body);
void debug_received_response(const char *response);

int main() {
    int sock;
    struct sockaddr_in server_address;

    // Step 1: Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Step 2: Define server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET; 
    server_address.sin_port = htons(PORT); 
    server_address.sin_addr.s_addr = inet_addr("192.168.1.1"); // Replace with actual SMTP server IP

    // Step 3: Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection to the SMTP server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Step 4: Wait for the server response
    char response[BUFFER_SIZE];
    recv(sock, response, sizeof(response) - 1, 0);
    debug_received_response(response);

    // Step 5: Send HELO command
    send_command(sock, "HELO localhost\r\n", "250");

    // Step 6: Send MAIL FROM command
    send_command(sock, "MAIL FROM:<sender@example.com>\r\n", "250");

    // Step 7: Send RCPT TO command
    send_command(sock, "RCPT TO:<recipient@example.com>\r\n", "250");

    // Step 8: Send DATA command
    send_command(sock, "DATA\r\n", "354");

    // Step 9: Send the email data
    send_email(sock, "sender@example.com", "recipient@example.com", "Test Subject", "This is the body of the email.\r\n");

    // Step 10: End the DATA stream
    send_command(sock, ".\r\n", "250");

    // Step 11: Send QUIT command
    send_command(sock, "QUIT\r\n", "221");

    // Step 12: Close the socket
    close(sock);
    printf("Email sent successfully!\n");
    return 0;
}

void send_command(int sock, const char *command, const char *expected_response) {
    send(sock, command, strlen(command), 0);
    char response[BUFFER_SIZE];
    recv(sock, response, sizeof(response) - 1, 0);
    debug_received_response(response);

    // Check if the response matches the expected response
    if (strncmp(response, expected_response, 3) != 0) {
        fprintf(stderr, "Unexpected response: %s\n", response);
        exit(EXIT_FAILURE);
    }
}

void send_email(int sock, const char *from, const char *to, const char *subject, const char *body) {
    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n", from, to, subject, body);
    send(sock, message, strlen(message), 0);
}

void debug_received_response(const char *response) {
    printf("Received response: %s\n", response);
}