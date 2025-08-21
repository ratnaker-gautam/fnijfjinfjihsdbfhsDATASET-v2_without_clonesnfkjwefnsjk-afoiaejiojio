//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110

void handle_error(const char *error_message) {
    perror(error_message);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    if (send(sockfd, command, strlen(command), 0) < 0) {
        handle_error("Error sending command");
    }
}

void get_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sockfd, buffer, BUFFER_SIZE - 1, 0) < 0) {
        handle_error("Error receiving response");
    }
    printf("%s", buffer);
}

void authenticate(int sockfd, const char *user, const char *pass) {
    char command[BUFFER_SIZE];

    // Send USER command
    snprintf(command, sizeof(command), "USER %s\r\n", user);
    send_command(sockfd, command);
    get_response(sockfd);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", pass);
    send_command(sockfd, command);
    get_response(sockfd);
}

void list_emails(int sockfd) {
    char command[] = "LIST\r\n";
    send_command(sockfd, command);
    get_response(sockfd);
}

void retrieve_email(int sockfd, int email_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %d\r\n", email_number);
    send_command(sockfd, command);
    get_response(sockfd);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    const char *pop3_server = "<POP3_SERVER>"; // e.g., "pop.example.com"
    const char *username = "<USER>";           // e.g., "user@example.com"
    const char *password = "<PASSWORD>";       // e.g., "yourpassword"

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("Socket creation failed");
    }

    // Set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);

    // Convert and set the server IP
    if (inet_pton(AF_INET, pop3_server, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address or address not supported");
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to the server failed");
    }

    // Get server response
    get_response(sockfd);

    // Authenticate user
    authenticate(sockfd, username, password);

    // List emails
    list_emails(sockfd);

    // Example to retrieve the first email, change as needed
    retrieve_email(sockfd, 1);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n");
    get_response(sockfd);

    // Close socket
    close(sockfd);
    return 0;
}