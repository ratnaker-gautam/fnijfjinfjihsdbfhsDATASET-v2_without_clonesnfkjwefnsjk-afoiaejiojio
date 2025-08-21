//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void die(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    char *server_ip = "your.pop3.server"; // Change this to your POP3 server
    char *username = "your_username"; // Change this to your username
    char *password = "your_password"; // Change this to your password

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        die("Could not create socket");
    }

    server.sin_addr.s_addr = inet_addr(server_ip);
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    // Connect to remote server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        die("Connection failed");
    }

    // Receive initial server response
    if (recv(sock, buffer, BUFFER_SIZE, 0) < 0) {
        die("Receive failed");
    }
    printf("Server: %s", buffer);

    // Send USER command
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        die("Send USER command failed");
    }

    // Receive server response
    if (recv(sock, buffer, BUFFER_SIZE, 0) < 0) {
        die("Receive failed");
    }
    printf("Server: %s", buffer);

    // Send PASS command
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        die("Send PASS command failed");
    }

    // Receive server response
    if (recv(sock, buffer, BUFFER_SIZE, 0) < 0) {
        die("Receive failed");
    }
    printf("Server: %s", buffer);

    // Send LIST command to retrieve message IDs
    snprintf(buffer, sizeof(buffer), "LIST\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        die("Send LIST command failed");
    }

    // Receive message IDs
    printf("Message IDs:\n");
    while (recv(sock, buffer, BUFFER_SIZE, 0) > 0) {
        if (strcmp(buffer, ".\r\n") == 0) {
            break; // End of message IDs
        }
        printf("%s", buffer);
    }

    // Send QUIT command
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        die("Send QUIT command failed");
    }

    // Close socket
    close(sock);
    return 0;
}