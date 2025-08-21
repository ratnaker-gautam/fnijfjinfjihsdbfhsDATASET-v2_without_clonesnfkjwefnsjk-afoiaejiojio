//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// Define constants
#define SERVER "pop.your-email.com" // Change to your POP3 server
#define USER "your-email@example.com" // Change to your email
#define PASS "your-password" // Change to your password
#define PORT 110 // Default POP3 port

// Function Prototypes
void send_command(int sockfd, const char *cmd);
void read_response(int sockfd);

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // AF_INET - IPv4, SOCK_STREAM - TCP
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Setup the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with server's IP address

    // Connect to POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        return 1;
    }

    // Read server's greeting
    read_response(sockfd);

    // Authenticate user
    char command[256];
    sprintf(command, "USER %s\r\n", USER);
    send_command(sockfd, command);
    read_response(sockfd);

    sprintf(command, "PASS %s\r\n", PASS);
    send_command(sockfd, command);
    read_response(sockfd);

    // Retrieve email count
    send_command(sockfd, "STAT\r\n");
    read_response(sockfd);

    // Get the first email
    send_command(sockfd, "RETR 1\r\n");
    read_response(sockfd);

    // Terminate the session
    send_command(sockfd, "QUIT\r\n");
    read_response(sockfd);

    // Close the socket
    close(sockfd);
    return 0;
}

// Function to send command to the server
void send_command(int sockfd, const char *cmd) {
    write(sockfd, cmd, strlen(cmd));
}

// Function to read and print response from the server
void read_response(int sockfd) {
    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("%s", buffer); // Print response to the console
        if (strstr(buffer, "\r\n")) {
            break; // Stop if we encounter end of line
        }
    }
}