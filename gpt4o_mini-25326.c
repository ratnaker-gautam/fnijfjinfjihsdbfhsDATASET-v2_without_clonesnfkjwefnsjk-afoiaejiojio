//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 587
#define BUFFER_SIZE 1024
#define EMAIL_MAX 256

// Function to connect to the SMTP server
int connect_to_smtp_server(const char *server_addr) {
    int sockfd;
    struct sockaddr_in server;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Unable to create socket!");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, server_addr, &server.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("Connection to SMTP server failed!");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to read server responses
void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
}

// Function to send data to the SMTP server
void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    printf("Sent: %s", cmd);
    read_response(sockfd);
}

// Function to send an email
void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, buffer);
    
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, buffer);
    
    send_command(sockfd, "DATA\r\n");

    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sockfd, buffer, strlen(buffer), 0);
    read_response(sockfd);
}

// Main function
int main() {
    const char *smtp_server = "your.smtp.server";
    const char *email_from = "you@example.com";
    const char *email_to = "recipient@example.com";
    const char *email_subject = "Futuristic Email Subject";
    const char *email_body = "This is the body of a futuristic email sent using a C-based SMTP client.";

    printf("Initializing connection to the SMTP server...\n");
    
    // Step 1: Connect to the SMTP server
    int sockfd = connect_to_smtp_server(smtp_server);
    read_response(sockfd);
    
    // Step 2: Start the SMTP communication
    send_command(sockfd, "EHLO localhost\r\n");
    
    // Authentication can go here (not implemented for simplicity)
    // send_command(sockfd, "AUTH LOGIN\r\n");
    
    // Step 3: Build and send the email
    send_email(sockfd, email_from, email_to, email_subject, email_body);
    
    // Step 4: Terminate the SMTP session
    send_command(sockfd, "QUIT\r\n");
    
    // Close the socket
    close(sockfd);

    printf("Futuristic email sent successfully! Connection closed.\n");
    return 0;
}