//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_email(const char *server, const char *from, const char *to, const char *subject, const char *body);
void validate_email(const char *email);
void secure_exit(const char *message, int code);

int main() {
    char smtp_server[100], from[100], to[100], subject[100], body[512];

    printf("Enter SMTP server address: ");
    fgets(smtp_server, sizeof(smtp_server), stdin);
    strtok(smtp_server, "\n"); // Remove newline character

    printf("Enter your email address: ");
    fgets(from, sizeof(from), stdin);
    strtok(from, "\n"); // Remove newline character

    validate_email(from);

    printf("Enter recipient's email address: ");
    fgets(to, sizeof(to), stdin);
    strtok(to, "\n"); // Remove newline character

    validate_email(to);
    
    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n"); // Remove newline character

    printf("Enter email body (end with END):\n");
    char line[512];
    strcpy(body, "");
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "END", 3) == 0) break;
        strncat(body, line, sizeof(body) - strlen(body) - 1);
    }

    send_email(smtp_server, from, to, subject, body);
    
    return 0;
}

void send_email(const char *server, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        secure_exit("Socket creation failed", EXIT_FAILURE);
    }
    
    // Configure server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert IP address from text to binary
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        secure_exit("Invalid address/ Address not supported", EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        secure_exit("Connection to the mail server failed", EXIT_FAILURE);
    }

    // Read server response
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);
    
    // Send HELO command
    snprintf(buffer, sizeof(buffer), "HELO %s\r\n", from);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);

    // Send MAIL FROM
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);

    // Send RCPT TO
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);

    // Send DATA
    send(sock, "DATA\r\n", 7, 0);
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);

    // Construct and send email data
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);

    // Send QUIT
    send(sock, "QUIT\r\n", 7, 0);
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s", buffer);

    close(sock);
}

void validate_email(const char *email) {
    // Validates email format with simple regex-like check
    if (strchr(email, '@') == NULL || strchr(email, '.') == NULL) {
        secure_exit("Invalid email format", EXIT_FAILURE);
    }
}

void secure_exit(const char *message, int code) {
    perror(message);
    exit(code);
}