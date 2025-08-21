//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_BUFFER_SIZE 1024
#define PORT 110 // POP3 Protocol

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int socket, const char *cmd) {
    write(socket, cmd, strlen(cmd));
    write(socket, "\r\n", 2);
}

void read_response(int socket) {
    char buffer[MAX_BUFFER_SIZE];
    int n;
    while ((n = read(socket, buffer, sizeof(buffer)-1)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
        if (buffer[0] == '.') break; // Ensure we break on end
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char username[100], password[100];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Failed to create socket");
    }
    
    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change to your email server IP

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Greet server
    read_response(sockfd);
    
    // Input username
    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0; // Strip newline

    // Input password
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Strip newline

    // Send USER command
    char command[MAX_BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);
    read_response(sockfd);
    
    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
    read_response(sockfd);

    // Send LIST command to get list of emails
    send_command(sockfd, "LIST");
    read_response(sockfd);

    // Send QUIT command to close connection
    send_command(sockfd, "QUIT");
    read_response(sockfd);

    // Close the socket
    close(sockfd);
    return 0;
}