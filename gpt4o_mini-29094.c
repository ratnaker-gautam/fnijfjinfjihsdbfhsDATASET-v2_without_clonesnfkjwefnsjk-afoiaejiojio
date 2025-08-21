//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    const char *server_ip = "your.pop3.server.ip"; // Change this to your POP3 server IP
    const char *username = "your_email@example.com"; // Change this to your email
    const char *password = "your_password"; // Change this to your password

    // Create a socket
    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket() error");
    }

    // Fill in server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    server_addr.sin_port = htons(POP3_PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("connect() error");
    }

    // Receive greeting from POP3 server
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("POP3 Server: %s", buffer);

    // Send USER command
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);

    // Receive server response
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server Response: %s", buffer);

    // Send PASS command
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);

    // Receive server response
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server Response: %s", buffer);

    // Retrieve messages
    char *command = "LIST\r\n";
    send(sock, command, strlen(command), 0);

    // Receive server response
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server Response: %s", buffer);

    // Fetch each message's size and UID
    char *line = strtok(buffer, "\r\n");
    while (line != NULL) {
        if (strncmp(line, "+OK", 3) != 0) {
            printf("%s\n", line);
        }
        line = strtok(NULL, "\r\n");
    }

    // Example: Fetch first email
    snprintf(buffer, sizeof(buffer), "RETR 1\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Receive email content
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Email Content:\n%s\n", buffer);

    // Send QUIT command
    send(sock, "QUIT\r\n", 7, 0);
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server Response: %s", buffer);

    // Close the socket
    close(sock);
    return 0;
}