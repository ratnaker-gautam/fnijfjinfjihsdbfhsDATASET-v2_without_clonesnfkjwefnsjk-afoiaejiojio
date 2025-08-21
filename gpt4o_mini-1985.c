//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024

// Function to create a socket and connect to the given server
int establish_connection(const char *server_ip, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to send and receive data from the server
void send_receive(int sockfd, const char *message) {
    char buffer[MAX_BUFFER_SIZE];

    write(sockfd, message, strlen(message));
    read(sockfd, buffer, sizeof(buffer) - 1);

    buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character
    printf("Server response: %s\n", buffer);
}

// Function to authenticate and fetch email
void fetch_email(int sockfd, const char *username, const char *password) {
    char command[MAX_BUFFER_SIZE];

    // Send USER command
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_receive(sockfd, command);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_receive(sockfd, command);

    // Send LIST command to get message ids
    send_receive(sockfd, "LIST\r\n");

    // Send RETR command to get a specific email (here it's fetching the first email)
    snprintf(command, sizeof(command), "RETR 1\r\n");
    send_receive(sockfd, command);

    // Send QUIT command to exit POP3 session
    send_receive(sockfd, "QUIT\r\n");
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server_ip> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *server_ip = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    printf("Connecting to POP3 server at %s...\n", server_ip);

    // Establish connection to POP3 server
    int sockfd = establish_connection(server_ip, 110);
    
    // Receive server greeting
    char buffer[MAX_BUFFER_SIZE];
    read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline
    printf("Server response: %s\n", buffer);

    // Authenticate and fetch email
    fetch_email(sockfd, username, password);

    // Close the socket
    close(sockfd);
    return EXIT_SUCCESS;
}