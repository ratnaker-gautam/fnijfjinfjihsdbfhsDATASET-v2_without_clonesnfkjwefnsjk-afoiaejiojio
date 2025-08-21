//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void check_response(int sock, const char *expectation) {
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (strncmp(buffer, expectation, 3) != 0) {
        fprintf(stderr, "SMTP Error: %s", buffer);
        exit(EXIT_FAILURE);
    }
    printf("Server Response: %s", buffer);
}

void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    printf("Client Command: %s", cmd);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char email[BUFFER_SIZE], from[BUFFER_SIZE], to[BUFFER_SIZE], subject[BUFFER_SIZE], body[BUFFER_SIZE];

    // Setting up the SMTP server connection
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return EXIT_FAILURE;
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change this to your SMTP server IP

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        return EXIT_FAILURE;
    }

    check_response(sock, "220"); // Expecting server greeting

    send_command(sock, "HELO localhost\r\n");
    check_response(sock, "250");

    // User input for email details
    printf("Enter your email address: ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0; // Remove newline

    send_command(sock, "MAIL FROM: <");
    send_command(sock, from);
    send_command(sock, ">\r\n");
    check_response(sock, "250");

    printf("Enter recipient's email address: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline

    send_command(sock, "RCPT TO: <");
    send_command(sock, to);
    send_command(sock, ">\r\n");
    check_response(sock, "250");

    // Subject and body inputs
    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline

    printf("Enter body (end with a single line '.' and then enter): \n");
    body[0] = '\0'; // Initialize body

    char temp[BUFFER_SIZE];
    while (1) {
        fgets(temp, sizeof(temp), stdin);
        if (strcmp(temp, ".\n") == 0) break; // End input check
        strcat(body, temp); // Append input to body
    }

    send_command(sock, "DATA\r\n");
    check_response(sock, "354");

    // Send subject and body
    send_command(sock, "Subject: ");
    send_command(sock, subject);
    send_command(sock, "\r\n\r\n");
    
    send_command(sock, body);
    send_command(sock, "\r\n.\r\n");
    check_response(sock, "250");

    send_command(sock, "QUIT\r\n");
    check_response(sock, "221");

    close(sock);
    printf("Email sent successfully!\n");
    return EXIT_SUCCESS;
}