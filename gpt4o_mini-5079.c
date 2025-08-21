//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void smtp_command(int socket, const char *command, const char *arg) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "%s %s\r\n", command, arg ? arg : "");
    send(socket, buffer, strlen(buffer), 0);

    // Receive response
    recv(socket, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null-terminate the buffer
    printf("SMTP Response: %s", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char *smtp_server = "smtp.example.com"; // Change to your SMTP server
    char *email_from = "from@example.com";   // Change to your email
    char *email_to = "to@example.com";       // Change to the recipient's email
    char *subject = "Surprise SMTP Test";
    char *body = "Hello,\nThis is a surprise SMTP test from a C program!\n";

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        return 1;
    }

    // Setup the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    server.sin_addr.s_addr = inet_addr("192.0.2.0"); // Change to your SMTP server's IP address

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection to the SMTP server failed");
        return 1;
    }

    printf("Connected to the SMTP server.\n");

    // Initiate the SMTP session
    smtp_command(sock, "HELO", "localhost");

    // Specify the sender
    smtp_command(sock, "MAIL", "FROM:<from@example.com>");

    // Specify the recipient
    smtp_command(sock, "RCPT", "TO:<to@example.com>");

    // Start the data transfer
    smtp_command(sock, "DATA", NULL);

    // Send the email headers and body
    char email[BUFFER_SIZE * 2];
    snprintf(email, sizeof(email), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, email_from, email_to, body);
    send(sock, email, strlen(email), 0);

    // Receive response for DATA command
    char response[BUFFER_SIZE];
    recv(sock, response, BUFFER_SIZE - 1, 0);
    response[BUFFER_SIZE - 1] = '\0';
    printf("Data Response: %s", response);

    // Terminate the session
    smtp_command(sock, "QUIT", NULL);

    // Close the socket
    close(sock);
    printf("SMTP session ended. Goodbye!\n");

    return 0;
}