//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 587
#define SERVER "smtp.gmail.com"
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);
}

void send_email(const char *from, const char *to, const char *subject, const char *body) {
    // Create socket
    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive server welcome message
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);

    // HELO
    send_command(sockfd, "EHLO localhost\r\n");

    // AUTH LOGIN
    send_command(sockfd, "AUTH LOGIN\r\n");

    // Base64 encode username and password
    const char *username = "your_email@gmail.com"; // Enter your email here
    const char *password = "your_password"; // Enter your password here

    // Encode function to convert text to Base64 (for authentication)
    void base64_encode(const char *input, char *output) {
        static const char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        int len = strlen(input);
        int i = 0, j = 0;
        unsigned char char_array_3[3], char_array_4[4];

        while (len--) {
            char_array_3[i++] = *(input++);
            if (i == 3) {
                char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
                char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
                char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
                char_array_4[3] = char_array_3[2] & 0x3f;

                for (i = 0; (i < 4); i++)
                    output[j++] = b64_table[char_array_4[i]];
                i = 0;
            }
        }

        if (i) {
            for (int k = i; k < 3; k++)
                char_array_3[k] = '\0';

            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (int k = 0; (k < i + 1); k++)
                output[j++] = b64_table[char_array_4[k]];

            while ((i++ < 3))
                output[j++] = '=';
        }

        output[j] = '\0';
    }

    char encoded_username[BUFFER_SIZE];
    char encoded_password[BUFFER_SIZE];
    base64_encode(username, encoded_username);
    base64_encode(password, encoded_password);
    
    // Send encoded username
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "%s\r\n", encoded_username);
    send_command(sockfd, cmd);

    // Send encoded password
    snprintf(cmd, sizeof(cmd), "%s\r\n", encoded_password);
    send_command(sockfd, cmd);

    // MAIL FROM
    snprintf(cmd, sizeof(cmd), "MAIL FROM: <%s>\r\n", from);
    send_command(sockfd, cmd);

    // RCPT TO
    snprintf(cmd, sizeof(cmd), "RCPT TO: <%s>\r\n", to);
    send_command(sockfd, cmd);

    // DATA
    send_command(sockfd, "DATA\r\n");

    // Send email header and body
    snprintf(cmd, sizeof(cmd), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sockfd, cmd, strlen(cmd), 0);

    // Quit
    send_command(sockfd, "QUIT\r\n");

    close(sockfd);
    printf("Email sent successfully to %s\n", to);
}

int main() {
    const char *from = "your_email@gmail.com"; // Sender email
    const char *to = "recipient@example.com"; // Recipient email
    const char *subject = "Test Email from C SMTP Client";
    const char *body = "Hello! This is a test email sent from a simple SMTP client written in C.";

    send_email(from, to, subject, body);
    
    return 0;
}