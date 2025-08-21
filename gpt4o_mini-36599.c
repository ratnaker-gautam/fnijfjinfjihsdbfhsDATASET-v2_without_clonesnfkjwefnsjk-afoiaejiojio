//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "pop.example.com" // Change this to your POP3 server
#define PORT 110                    // Default POP3 port
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    send(sockfd, "\r\n", 2, 0); // POP3 protocol requires CRLF
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    response[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
}

void pop3_login(int sockfd, const char *user, const char *pass) {
    char response[BUFFER_SIZE];

    // Send USER command
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "USER %s", user);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Send PASS command
    snprintf(cmd, sizeof(cmd), "PASS %s", pass);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);
}

void list_emails(int sockfd) {
    char response[BUFFER_SIZE];

    // Send LIST command
    send_command(sockfd, "LIST", response);
    printf("Server: %s", response);

    if (strncmp(response, "+OK", 3) == 0) {
        printf("Email List:\n");
        printf("%s", response);

        // Read until the end of the list
        while (recv(sockfd, response, BUFFER_SIZE - 1, 0) > 0) {
            if (strstr(response, ".") != NULL) break;
            printf("%s", response);
        }
    }
}

void disconnect(int sockfd) {
    char response[BUFFER_SIZE];
    send_command(sockfd, "QUIT", response);
    printf("Server: %s", response);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];
    char username[50], password[50];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Use your actual server IP here

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive welcome message
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Server: %s", response);

    // Get user credentials
    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    strtok(username, "\n"); // Remove newline character

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    strtok(password, "\n"); // Remove newline character

    // Login to the server
    pop3_login(sockfd, username, password);

    // List emails
    list_emails(sockfd);

    // Clean up and disconnect
    disconnect(sockfd);
    close(sockfd);
    return 0;
}