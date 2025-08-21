//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 2048

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

bool send_command(int sockfd, const char *command, char *response) {
    // Sending command to server
    if (send(sockfd, command, strlen(command), 0) < 0) {
        return false;
    }
    
    // Receiving response from server
    memset(response, 0, BUFFER_SIZE);
    if (recv(sockfd, response, BUFFER_SIZE - 1, 0) < 0) {
        return false;
    }
    return true;
}

void connect_to_imap_server(const char *hostname, int port) {
    int sockfd;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Creating socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        error("Connecting to server failed");
    }

    // Greeting message
    printf("Connected to IMAP server on %s:%d\n", hostname, port);
    
    // Read and display server greeting
    if (!send_command(sockfd, "A001 CAPABILITY\r\n", response)) {
        close(sockfd);
        error("Failed to send command");
    }
    
    printf("Server response: %s\n", response);
    
    // Perform LOGIN here, usually requires username and password
    char *username = "your_username";
    char *password = "your_password";
    char login_command[BUFFER_SIZE];
    snprintf(login_command, sizeof(login_command), "A002 LOGIN %s %s\r\n", username, password);
    
    if (!send_command(sockfd, login_command, response)) {
        close(sockfd);
        error("Failed to send LOGIN command");
    }
    
    printf("Server response: %s\n", response);
    
    // Fetch mailboxes
    if (!send_command(sockfd, "A003 LIST \"\" \"*\"\r\n", response)) {
        close(sockfd);
        error("Failed to send LIST command");
    }
    
    printf("Server response: %s\n", response);
    
    // Here, you could add more commands like SELECT, FETCH, etc.
    
    // LOGOUT
    if (!send_command(sockfd, "A004 LOGOUT\r\n", response)) {
        close(sockfd);
        error("Failed to send LOGOUT command");
    }
    
    printf("Server response: %s\n", response);
    
    close(sockfd);
}

int main() {
    const char *hostname = "imap.example.com";
    connect_to_imap_server(hostname, IMAP_PORT);
    return 0;
}