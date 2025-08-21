//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

#define IMAP_PORT 143
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    send(sock, "\r\n", 2, 0);
}

void read_response(int sock, char *buffer, size_t size) {
    if (recv(sock, buffer, size - 1, 0) < 0) {
        error_exit("Failed to receive response");
    }
    buffer[size - 1] = '\0'; // null-terminate the response
}

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_exit("Socket creation failed");
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(IMAP_PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change to your server's IP

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error_exit("Connection to the server failed");
    }

    // Read server greeting
    read_response(sock, buffer, BUFFER_SIZE);
    printf("Server: %s\n", buffer);

    // Login to the IMAP server
    char *username = "your_username"; // Change to your username
    char *password = "your_password"; // Change to your password
    char login_command[BUFFER_SIZE];

    snprintf(login_command, sizeof(login_command), "A001 LOGIN %s %s", username, password);
    send_command(sock, login_command);
    read_response(sock, buffer, BUFFER_SIZE);
    printf("Login Response: %s\n", buffer);

    // Select the inbox
    send_command(sock, "A002 SELECT INBOX");
    read_response(sock, buffer, BUFFER_SIZE);
    printf("INBOX Response: %s\n", buffer);

    // Fetch the messages
    send_command(sock, "A003 FETCH 1:* (ENVELOPE)");
    read_response(sock, buffer, BUFFER_SIZE);
    printf("FETCH Response: %s\n", buffer);

    // Logout
    send_command(sock, "A004 LOGOUT");
    read_response(sock, buffer, BUFFER_SIZE);
    printf("Logout Response: %s\n", buffer);

    // Close the socket
    close(sock);
    return 0;
}