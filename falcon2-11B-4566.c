//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to send a SMTP command to the server
int send_smtp_command(int socket_fd, char* command) {
    if (write(socket_fd, command, strlen(command)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to send a plain text message to the server
int send_message(int socket_fd, char* message) {
    if (write(socket_fd, message, strlen(message)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to receive a response from the server
int receive_response(int socket_fd) {
    char buffer[1000];
    int bytes_read = read(socket_fd, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    return bytes_read;
}

int main() {
    // Create a TCP socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Create an IPv4 address structure
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(25); // SMTP port
    server_address.sin_addr.s_addr = inet_addr("smtp.example.com"); // SMTP server

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a HELO command
    char* heloo_command = "HELO test";
    if (send_smtp_command(socket_fd, heloo_command) < 0) {
        exit(EXIT_FAILURE);
    }

    // Send an EHLO command
    char* ehlo_command = "EHLO test";
    if (send_smtp_command(socket_fd, ehlo_command) < 0) {
        exit(EXIT_FAILURE);
    }

    // Send a MAIL FROM command
    char* mail_from_command = "MAIL FROM:<user@example.com>";
    if (send_smtp_command(socket_fd, mail_from_command) < 0) {
        exit(EXIT_FAILURE);
    }

    // Send a RCPT TO command
    char* rcpt_to_command = "RCPT TO:<recipient@example.com>";
    if (send_smtp_command(socket_fd, rcpt_to_command) < 0) {
        exit(EXIT_FAILURE);
    }

    // Send a DATA command
    char* data_command = "DATA";
    if (send_smtp_command(socket_fd, data_command) < 0) {
        exit(EXIT_FAILURE);
    }

    // Send a message
    char* message = "Subject: Test Message\n\nThis is a test message.";
    if (send_message(socket_fd, message) < 0) {
        exit(EXIT_FAILURE);
    }

    // Send a QUIT command
    char* quit_command = "QUIT";
    if (send_smtp_command(socket_fd, quit_command) < 0) {
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    int bytes_received = receive_response(socket_fd);

    // Close the socket
    close(socket_fd);

    return 0;
}