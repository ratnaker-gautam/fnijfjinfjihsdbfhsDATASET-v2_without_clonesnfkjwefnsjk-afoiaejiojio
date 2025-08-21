//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void send_command(int sock, const char *command) {
    char buffer[BUFFER_SIZE];
    send(sock, command, strlen(command), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);
}

void smtp_connect(const char *server) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to Server Failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer); // Greeting from SMTP server

    send_command(sock, "HELO example.com\r\n");
    send_command(sock, "MAIL FROM:<you@example.com>\r\n");
    send_command(sock, "RCPT TO:<recipient@example.com>\r\n");
    
    send(sock, "DATA\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer); // Ready for data
    
    const char *message = "Subject: Hello World\r\n"
                          "To: recipient@example.com\r\n"
                          "From: you@example.com\r\n"
                          "\r\n"
                          "This is a test email sent from a C program!\r\n"
                          ".\r\n"; // Message terminates with a single period on a line

    send(sock, message, strlen(message), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer); // Email sent confirmation
    
    send_command(sock, "QUIT\r\n");
    close(sock);
}

int main() {
    const char *smtp_server = "127.0.0.1"; // Local SMTP server for testing
    
    printf("Connecting to SMTP server: %s\n", smtp_server);
    smtp_connect(smtp_server);
    
    return 0;
}