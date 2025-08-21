//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25 // Standard SMTP port
#define BUFFER_SIZE 1024 // Buffer size for communication

void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server: %s\n", response);
}

int main() {
    // The canvas of our SMTP painter
    char *smtp_server = "smtp.example.com"; // Set your SMTP server here
    char *from_email = "your_email@example.com";
    char *to_email = "recipient@example.com";
    char *subject = "Artistic Email Subject";
    char *message_body = "Hello, this is an artistic email body!\nBest Regards,\nArtistic SMTP Client";

    // A brush for the canvas, we'll make our socket connection
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // The SMTP server address we want to paint our masterpiece to
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Change to the IP of your server

    // Lets us gently send our brush across the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        return EXIT_FAILURE;
    }

    char response[BUFFER_SIZE];
    
    // Begin our SMTP session
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server: %s\n", response); // Welcome message from server

    // HELO command
    send_command(sockfd, "HELO localhost\r\n", response);

    // MAIL FROM command
    char mail_from_buf[BUFFER_SIZE];
    snprintf(mail_from_buf, BUFFER_SIZE, "MAIL FROM: <%s>\r\n", from_email);
    send_command(sockfd, mail_from_buf, response);

    // RCPT TO command
    char rcpt_to_buf[BUFFER_SIZE];
    snprintf(rcpt_to_buf, BUFFER_SIZE, "RCPT TO: <%s>\r\n", to_email);
    send_command(sockfd, rcpt_to_buf, response);

    // DATA command
    send_command(sockfd, "DATA\r\n", response);

    // Constructing the email message
    char email_message[BUFFER_SIZE];
    snprintf(email_message, BUFFER_SIZE, "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", 
             subject, from_email, to_email, message_body);
    
    // Sending email content
    send_command(sockfd, email_message, response);

    // QUIT command to end the session
    send_command(sockfd, "QUIT\r\n", response);

    // Closing the socket
    close(sockfd);
    printf("Email has been sent in artistic fashion!\n");
    return EXIT_SUCCESS;
}