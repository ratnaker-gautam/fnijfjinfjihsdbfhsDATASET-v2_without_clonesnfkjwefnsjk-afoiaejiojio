//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 587 // SMTP Port
#define BUFFER_SIZE 1024

void error_exit(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd) {
    write(sockfd, cmd, strlen(cmd));
}

void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(sockfd, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) error_exit("Failed to read response");
    buffer[bytes_read] = '\0';
    printf("%s", buffer);
}

void connect_to_smtp_server(const char *smtp_server) {
    int sockfd;
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_exit("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_exit("Connection to SMTP server failed");
    }

    read_response(sockfd);
    
    // HELO command
    send_command(sockfd, "HELO localhost\r\n");
    read_response(sockfd);
    
    // Authenticate - Example only, real implementation needs proper handling!
    send_command(sockfd, "AUTH LOGIN\r\n");
    read_response(sockfd);
    
    // Send email
    send_command(sockfd, "MAIL FROM: <youremail@example.com>\r\n");
    read_response(sockfd);
    
    send_command(sockfd, "RCPT TO: <recipient@example.com>\r\n");
    read_response(sockfd);

    send_command(sockfd, "DATA\r\n");
    read_response(sockfd);
    
    send_command(sockfd, "Subject: Test Email\r\n");
    send_command(sockfd, "This is a test email.\r\n.\r\n");
    read_response(sockfd);

    // Quit command
    send_command(sockfd, "QUIT\r\n");
    read_response(sockfd);

    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <smtp_server_ip>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Connecting to SMTP server at %s...\n", argv[1]);
    
    connect_to_smtp_server(argv[1]);
    printf("Email sent successfully!\n");
    
    return 0;
}