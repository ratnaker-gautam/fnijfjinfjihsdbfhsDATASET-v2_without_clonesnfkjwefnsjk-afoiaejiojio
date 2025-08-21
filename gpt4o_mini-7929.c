//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void send_email(const char *smtp_server, int port, const char *username, const char *password, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    // Convert IP address
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address or address not supported");
        return;
    }

    // Connect to SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        return;
    }

    // Read server response
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send HELO command
    send(sock, "HELO localhost\r\n", strlen("HELO localhost\r\n"), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Authenticate
    char auth[BUFFER_SIZE];
    snprintf(auth, sizeof(auth), "AUTH LOGIN\r\n");
    send(sock, auth, strlen(auth), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send username
    send(sock, username, strlen(username), 0);
    send(sock, "\r\n", strlen("\r\n"), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send password
    send(sock, password, strlen(password), 0);
    send(sock, "\r\n", strlen("\r\n"), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send Mail command
    snprintf(auth, sizeof(auth), "MAIL FROM:<%s>\r\n", username);
    send(sock, auth, strlen(auth), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send recipient
    snprintf(auth, sizeof(auth), "RCPT TO:<%s>\r\n", to);
    send(sock, auth, strlen(auth), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send DATA command
    send(sock, "DATA\r\n", strlen("DATA\r\n"), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send email content
    snprintf(auth, sizeof(auth), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sock, auth, strlen(auth), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send QUIT command
    send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    close(sock);
    printf("Email sent successfully!\n");
}

int main() {
    char smtp_server[] = "smtp.example.com"; // Placeholder for your SMTP server address
    int port = 587; // Port for SMTP
    char username[] = "your_email@example.com"; // Placeholder for your username
    char password[] = "your_password"; // Placeholder for your password
    char to[] = "recipient@example.com"; // Placeholder for the recipient's address
    char subject[] = "Hello from C Email Client!";
    char body[] = "This is a test email sent from my awesome C email client!";

    printf("Starting email client...\n");
    send_email(smtp_server, port, username, password, to, subject, body);

    return 0;
}