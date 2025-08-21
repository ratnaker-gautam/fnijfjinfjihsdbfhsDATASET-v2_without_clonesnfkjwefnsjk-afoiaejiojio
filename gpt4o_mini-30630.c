//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXBUF 1024
#define POP3_PORT 110
#define SERVER "pop.example.com"

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_server(int *sockfd, struct sockaddr_in *server_addr) {
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        handle_error("Error creating socket");
    }

    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, SERVER, &server_addr->sin_addr) <= 0) {
        handle_error("Invalid address");
    }

    if (connect(*sockfd, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        handle_error("Connection failed");
    }
}

void send_command(int sockfd, const char *cmd) {
    char buffer[MAXBUF];
    snprintf(buffer, MAXBUF, "%s\r\n", cmd);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        handle_error("Failed to send command");
    }
}

char *receive_response(int sockfd) {
    char *response = malloc(MAXBUF);
    if (!response) {
        handle_error("Memory allocation failed for response");
    }
    memset(response, 0, MAXBUF);
    
    ssize_t bytes_received = recv(sockfd, response, MAXBUF - 1, 0);
    if (bytes_received < 0) {
        free(response);
        handle_error("Failed to receive response");
    }

    return response;
}

void pop3_authentication(int sockfd, const char *username, const char *password) {
    char *response;

    // Send USER command
    send_command(sockfd, username);
    response = receive_response(sockfd);
    printf("Response: %s", response);
    free(response);

    // Send PASS command
    send_command(sockfd, password);
    response = receive_response(sockfd);
    printf("Response: %s", response);
    free(response);
}

void list_messages(int sockfd) {
    send_command(sockfd, "LIST");
    char *response = receive_response(sockfd);
    printf("Message List:\n%s", response);
    free(response);
}

void retrieve_message(int sockfd, const char *msg_number) {
    char command[MAXBUF];
    snprintf(command, MAXBUF, "RETR %s", msg_number);
    
    send_command(sockfd, command);
    char *response = receive_response(sockfd);
    printf("Message Content:\n%s", response);
    free(response);
}

void quit_session(int sockfd) {
    send_command(sockfd, "QUIT");
    char *response = receive_response(sockfd);
    printf("Response on QUIT: %s", response);
    free(response);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Securely input username and password
    char username[MAXBUF], password[MAXBUF];
    printf("Enter username: ");
    fgets(username, MAXBUF, stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline

    printf("Enter password: ");
    fgets(password, MAXBUF, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline

    // Connection to the POP3 server
    connect_to_server(&sockfd, &server_addr);
    printf("Connected to server: %s\n", SERVER);

    // POP3 Authentication
    char auth_cmd[MAXBUF];
    snprintf(auth_cmd, MAXBUF, "USER %s", username);
    pop3_authentication(sockfd, auth_cmd, password);

    // List messages
    list_messages(sockfd);

    // Retrieve a message (hardcoded to first for demo)
    retrieve_message(sockfd, "1");

    // Exit cleanly
    quit_session(sockfd);
    close(sockfd);
    printf("Connection closed.\n");
    return 0;
}