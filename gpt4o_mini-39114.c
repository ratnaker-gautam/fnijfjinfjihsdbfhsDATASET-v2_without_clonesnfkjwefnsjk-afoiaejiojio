//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 110
#define BUFFER_SIZE 1024

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void pop3_send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
}

void receive_response(int sock, char *response) {
    recv(sock, response, BUFFER_SIZE - 1, 0);
    printf("Server Response: %s", response);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char response[BUFFER_SIZE];

    // Initialize the socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket Creation Failed");
        return 1;
    }

    // Configure the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Use your POP3 server IP

    // Try to connect to the POP3 server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection Failed");
        close(sock);
        return 1;
    }

    printf("Connected to POP3 server!\n");

    // Receive the welcome message
    receive_response(sock, response);
    
    // Login credentials
    const char *username = "your_username@example.com"; // Change this
    const char *password = "your_password"; // Change this
    
    // Construct the USER command
    char command[BUFFER_SIZE];
    clear_buffer(command, BUFFER_SIZE);
    snprintf(command, BUFFER_SIZE, "USER %s\r\n", username);
    pop3_send_command(sock, command);
    receive_response(sock, response);
    
    // Construct the PASS command
    clear_buffer(command, BUFFER_SIZE);
    snprintf(command, BUFFER_SIZE, "PASS %s\r\n", password);
    pop3_send_command(sock, command);
    receive_response(sock, response);

    // List messages
    pop3_send_command(sock, "LIST\r\n");
    receive_response(sock, response);

    // Retrieve an email by number (Let's fetch number 1 for excitement!)
    clear_buffer(command, BUFFER_SIZE);
    snprintf(command, BUFFER_SIZE, "RETR 1\r\n");
    pop3_send_command(sock, command);
    receive_response(sock, response);

    // Logout from the server
    pop3_send_command(sock, "QUIT\r\n");
    receive_response(sock, response);

    // Clean up and exit
    close(sock);
    printf("Disconnected from POP3 server, see you next time!\n");

    return 0;
}