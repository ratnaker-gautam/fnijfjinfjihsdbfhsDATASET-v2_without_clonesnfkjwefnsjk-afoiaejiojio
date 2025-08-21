//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command);
void receive_response(int sockfd);
void prepare_email(const char *from, const char *to, const char *subject, const char *body);

int main() {
    // Artful declarations of variables, ensuring we have a canvas to paint on
    int sockfd;
    struct sockaddr_in server_addr;
    char *smtp_server = "smtp.example.com"; // Change this to your SMTP server
    char from[100], to[100], subject[200], body[1024];

    // Compose your email like the strokes of a brush
    printf("Enter sender's email (from): ");
    fgets(from, sizeof(from), stdin);
    strtok(from, "\n"); // Remove newline character

    printf("Enter recipient's email (to): ");
    fgets(to, sizeof(to), stdin);
    strtok(to, "\n"); // Remove newline character

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n"); // Remove newline character

    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);
    strtok(body, "\n"); // Remove newline character

    // Create a colorful brush - the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Set the artwork's frame - the server attributes
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    // Connect to the SMTP server, creating a bond with the universe
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to the SMTP server");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's welcoming response
    receive_response(sockfd);

    // Send 'HELO' command to the server
    send_command(sockfd, "HELO localhost");
    receive_response(sockfd);

    // Set the sender's address
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>", from);
    send_command(sockfd, command);
    receive_response(sockfd);

    // Set the recipient's address
    snprintf(command, sizeof(command), "RCPT TO:<%s>", to);
    send_command(sockfd, command);
    receive_response(sockfd);

    // Start sending the email data
    send_command(sockfd, "DATA");
    receive_response(sockfd);
    
    // Create the email content to send, a symphony in text
    snprintf(command, sizeof(command),
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".",
             subject, from, to, body);
    
    // Send the email content
    send_command(sockfd, command);
    receive_response(sockfd);

    // Send the 'QUIT' command to end interaction with the server
    send_command(sockfd, "QUIT");
    receive_response(sockfd);

    // End our art piece - close the socket
    close(sockfd);
    printf("Email sent successfully!\n");
    return EXIT_SUCCESS;
}

void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2); // SMTP requires CRLF
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer); // Display the server's response
}