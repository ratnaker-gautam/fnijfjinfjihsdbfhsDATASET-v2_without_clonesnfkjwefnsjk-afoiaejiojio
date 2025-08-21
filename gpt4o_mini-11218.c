//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void pop3_send_command(int sockfd, const char *command, char *response) {
    // Send command to POP3 server
    if (send(sockfd, command, strlen(command), 0) < 0) {
        error("Error sending command");
    }
    // Receive server response
    if (recv(sockfd, response, BUFFER_SIZE, 0) < 0) {
        error("Error receiving response");
    }
}

void pop3_login(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send USER command
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    pop3_send_command(sockfd, command, response);
    printf("Response: %s", response);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    pop3_send_command(sockfd, command, response);
    printf("Response: %s", response);
}

void pop3_list_mailboxes(int sockfd) {
    char response[BUFFER_SIZE];
    
    // Send LIST command
    const char *command = "LIST\r\n";
    pop3_send_command(sockfd, command, response);
    printf("Response: %s", response);
}

void pop3_retrieve_email(int sockfd, int msg_num) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send RETR command
    snprintf(command, sizeof(command), "RETR %d\r\n", msg_num);
    pop3_send_command(sockfd, command, response);
    printf("Response: %s", response);
}

void pop3_quit(int sockfd) {
    char response[BUFFER_SIZE];
    
    // Send QUIT command
    const char *command = "QUIT\r\n";
    pop3_send_command(sockfd, command, response);
    printf("Response: %s", response);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    int sockfd;
    struct sockaddr_in server_addr;
    
    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to the server failed");
    }

    // Read server greeting
    char response[BUFFER_SIZE];
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server: %s", response);

    // Log in to the POP3 server
    pop3_login(sockfd, username, password);
    
    // List mailboxes
    pop3_list_mailboxes(sockfd);

    // Retrieve first email (for demonstration)
    pop3_retrieve_email(sockfd, 1);

    // Send QUIT command to log out
    pop3_quit(sockfd);

    // Close socket
    close(sockfd);
    
    return 0;
}