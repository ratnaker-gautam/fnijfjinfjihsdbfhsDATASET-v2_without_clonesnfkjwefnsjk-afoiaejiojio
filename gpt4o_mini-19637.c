//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 587

void clear_buffer(char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
}

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_email(int socket, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "EHLO localhost\r\n");
    send(socket, buffer, strlen(buffer), 0);
    clear_buffer(buffer);
    
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
    
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", from);
    send(socket, buffer, strlen(buffer), 0);
    clear_buffer(buffer);
    
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
    
    snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", to);
    send(socket, buffer, strlen(buffer), 0);
    clear_buffer(buffer);
    
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
    
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(socket, buffer, strlen(buffer), 0);
    clear_buffer(buffer);
    
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
    
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(socket, buffer, strlen(buffer), 0);
    clear_buffer(buffer);
    
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
    
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(socket, buffer, strlen(buffer), 0);
    clear_buffer(buffer);
    
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s\n", buffer);
}

int main() {
    int socket_desc;
    struct sockaddr_in server;
    const char *smtp_server = "smtp.example.com"; // Replace with actual SMTP server
    const char *from_address = "your_email@example.com"; // Replace with your email
    const char *to_address = "recipient_email@example.com"; // Replace with recipient email
    const char *email_subject = "Hello from C Email Client";
    const char *email_body = "This is a test email sent from my C email client.";

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        error_handling("Could not create socket");
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    server.sin_addr.s_addr = inet_addr("192.168.1.1"); // Replace with actual server IP

    // Connect to the SMTP server
    if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error_handling("Connection failed");
    }
    
    printf("Connected to SMTP server\n");
    
    send_email(socket_desc, from_address, to_address, email_subject, email_body);
    
    close(socket_desc);
    return 0;
}