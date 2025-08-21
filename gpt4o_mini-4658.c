//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "pop.your-email-provider.com"
#define PORT 110
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

void print_response(const char *response) {
    printf("Response: %s\n", response);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char username[50] = "your_username";
    char password[50] = "your_password";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read server greeting
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    print_response(buffer);

    // Send USER command
    snprintf(buffer, sizeof(buffer), "USER %s", username);
    send_command(sockfd, buffer, buffer);
    print_response(buffer);

    // Send PASS command
    snprintf(buffer, sizeof(buffer), "PASS %s", password);
    send_command(sockfd, buffer, buffer);
    print_response(buffer);

    // Send LIST command
    send_command(sockfd, "LIST", buffer);
    print_response(buffer);

    // Send RETR command for the first message
    send_command(sockfd, "RETR 1", buffer);
    print_response(buffer);

    // Send QUIT command to logout
    send_command(sockfd, "QUIT", buffer);
    print_response(buffer);

    // Cleanup
    close(sockfd);
    return EXIT_SUCCESS;
}