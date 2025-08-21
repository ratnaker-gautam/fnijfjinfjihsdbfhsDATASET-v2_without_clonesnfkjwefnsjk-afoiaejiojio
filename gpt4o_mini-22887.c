//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

// Function to connect to POP3 server
int connect_server(const char *server_ip) {
    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    return sockfd;
}

// Function to read server response
void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    read(sockfd, buffer, BUFFER_SIZE - 1);
    printf("Server: %s\n", buffer);
}

// Function to send command and read response
void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2); // Terminate the command with CRLF
    read_response(sockfd);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <POP3_Server_IP> <Username>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *server_ip = argv[1];
    const char *username = argv[2];
    char command[BUFFER_SIZE];
    
    int sockfd = connect_server(server_ip);
    read_response(sockfd);

    // User login
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);

    printf("Enter your password: ");
    char password[BUFFER_SIZE];
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);

    // List messages
    send_command(sockfd, "LIST");

    // Optionally, check the first message
    send_command(sockfd, "RETR 1");

    // Close connection
    send_command(sockfd, "QUIT");
    close(sockfd);

    return EXIT_SUCCESS;
}