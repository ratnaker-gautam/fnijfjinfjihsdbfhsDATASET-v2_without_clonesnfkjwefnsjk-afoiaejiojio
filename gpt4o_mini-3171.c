//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_EMAIL_SIZE 2048
#define MAX_BUFFER_SIZE 2048
#define SMTP_PORT 587

void send_command(int sockfd, const char *cmd) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
}

void read_response(int sockfd) {
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received;
    while ((bytes_received = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_received] = '\0';
        printf("%s", buffer);
        if (buffer[3] == ' ') break; // End of response
    }
}

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    if (argc < 5) {
        printf("Usage: %s <SMTP Server> <From Email> <To Email> <Subject> <Body>\n", argv[0]);
        return 1;
    }

    const char *smtp_server = argv[1];
    const char *from_email = argv[2];
    const char *to_email = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sockfd);
        return 1;
    }

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }

    // Read initial server response
    read_response(sockfd);

    // Send HELO command
    send_command(sockfd, "HELO localhost");
    read_response(sockfd);

    // Send MAIL FROM command
    char mail_from_cmd[MAX_EMAIL_SIZE];
    snprintf(mail_from_cmd, sizeof(mail_from_cmd), "MAIL FROM:<%s>", from_email);
    send_command(sockfd, mail_from_cmd);
    read_response(sockfd);

    // Send RCPT TO command
    char rcpt_to_cmd[MAX_EMAIL_SIZE];
    snprintf(rcpt_to_cmd, sizeof(rcpt_to_cmd), "RCPT TO:<%s>", to_email);
    send_command(sockfd, rcpt_to_cmd);
    read_response(sockfd);

    // Send DATA command
    send_command(sockfd, "DATA");
    read_response(sockfd);

    // Send email headers and body
    char email_data[MAX_EMAIL_SIZE];
    snprintf(email_data, sizeof(email_data),
        "Subject: %s\r\n"
        "From: %s\r\n"
        "To: %s\r\n"
        "\r\n"
        "%s\r\n"
        ".",
        subject, from_email, to_email, body);
    
    send_command(sockfd, email_data);
    read_response(sockfd);

    // Send QUIT command
    send_command(sockfd, "QUIT");
    read_response(sockfd);

    // Close the socket
    close(sockfd);
    return 0;
}