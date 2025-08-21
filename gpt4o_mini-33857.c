//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Setting up the SMTP server details
    const char *smtp_server = "smtp.example.com"; // Change to your SMTP server
    const char *email_user = "your_email@example.com"; // Your email
    const char *email_pass = "your_password"; // Your email password

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Could not create socket");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert the IP address
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Receive server response
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Send HELO command
    snprintf(buffer, sizeof(buffer), "HELO %s\r\n", smtp_server);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Login with user credentials
    snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Base64 encode email_user and email_pass
    // Note: This is a simplified version. You should use a proper Base64 encoding method in production.
    const char *encoded_user = "eW91cl91c2Vy"; // base64 of your_email@example.com
    const char *encoded_pass = "eW91cl9wYXNz"; // base64 of your_password
    snprintf(buffer, sizeof(buffer), "%s\r\n", encoded_user);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "%s\r\n", encoded_pass);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Email metadata
    char recipient[50], subject[50], body[500];
    printf("Enter recipient email: ");
    fgets(recipient, sizeof(recipient), stdin);
    strtok(recipient, "\n");
    
    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n");

    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);
    strtok(body, "\n");

    // Send MAIL FROM
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", email_user);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Send RCPT TO
    snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", recipient);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Send DATA
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Send the email content
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\n%s\r\n.\r\n", subject, body);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // End the session
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Close the socket
    close(sock);

    return 0;
}