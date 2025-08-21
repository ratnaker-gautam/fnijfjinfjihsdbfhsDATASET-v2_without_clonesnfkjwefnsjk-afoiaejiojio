//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 587
#define SERVER "smtp.example.com" // Change this to your SMTP server
#define BUFFER_SIZE 1024

void send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
}

void receive_response(int socket, char *buffer) {
    recv(socket, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        return 1;
    }

    // Set up the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("192.168.1.1"); // Change this to your SMTP server IP

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection to SMTP server failed");
        return 1;
    }

    printf("Connected to SMTP server.\n");

    // Receive server greeting
    receive_response(sock, buffer);

    // Send EHLO command
    send_command(sock, "EHLO localhost\r\n");
    receive_response(sock, buffer);

    // Send AUTH LOGIN
    send_command(sock, "AUTH LOGIN\r\n");
    receive_response(sock, buffer);

    // Base64 encode your username and password (replace with actual values)
    send_command(sock, "dXNlcm5hbWU=\r\n"); // base64(username)
    receive_response(sock, buffer);
    send_command(sock, "cGFzc3dvcmQ=\r\n"); // base64(password)
    receive_response(sock, buffer);

    // Specify the sender and receiver
    send_command(sock, "MAIL FROM:<sender@example.com>\r\n");
    receive_response(sock, buffer);
    send_command(sock, "RCPT TO:<receiver@example.com>\r\n");
    receive_response(sock, buffer);

    // Send DATA command
    send_command(sock, "DATA\r\n");
    receive_response(sock, buffer);

    // Sending the email content
    send_command(sock, "Subject: Test Email\r\n");
    send_command(sock, "This is a test email.\r\n");
    send_command(sock, ".\r\n"); // End of message
    receive_response(sock, buffer);

    // Send QUIT command
    send_command(sock, "QUIT\r\n");
    receive_response(sock, buffer);

    // Close socket
    close(sock);
    return 0;
}