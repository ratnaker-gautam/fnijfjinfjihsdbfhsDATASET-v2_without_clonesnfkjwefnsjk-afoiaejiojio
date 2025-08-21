//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <pop3_server> <username>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *pop3_server = argv[1];
    const char *username = argv[2];
    char password[100];
    
    printf("Password for user %s: ", username);
    if (fgets(password, sizeof(password), stdin) == NULL) {
        error_exit("Error reading password");
    }
    // Remove newline character from password
    password[strcspn(password, "\n")] = 0;

    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_exit("Socket creation failed");
    }

    // Setting up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, pop3_server, &server_addr.sin_addr) <= 0) {
        error_exit("Invalid address/ Address not supported");
    }

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_exit("Connection to POP3 server failed");
    }

    // Read server greeting
    if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) < 0) {
        error_exit("Failed to receive server greeting");
    }
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null-termination
    printf("Server: %s\n", buffer);

    // Simple POP3 command/response loop
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Response: %s\n", buffer);

    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Response: %s\n", buffer);

    // Retrieve the number of messages
    send(sockfd, "STAT\r\n", strlen("STAT\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("STAT Response: %s\n", buffer);

    // Retrieve messages
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("LIST Response: %s\n", buffer);

    // Close the connection
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Quit Response: %s\n", buffer);

    close(sockfd);
    return 0;
}