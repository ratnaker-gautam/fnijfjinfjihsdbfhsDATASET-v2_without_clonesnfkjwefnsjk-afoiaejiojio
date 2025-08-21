//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024
#define MAX_COMMAND_LENGTH 256

// Function to connect to the POP3 server
int connect_to_pop3_server(const char *hostname) {
    struct sockaddr_in server_address;
    int sockfd;

    // create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set server details
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    
    // convert hostname to IP address
    struct in_addr addr;
    if (inet_pton(AF_INET, hostname, &addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }
    server_address.sin_addr = addr;

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to send a command to the POP3 server
void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Send command to the server
    snprintf(buffer, BUFFER_SIZE, "%s\r\n", command);
    send(sockfd, buffer, strlen(buffer), 0);
    
    // Receive the response
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server response: %s", buffer);
}

// Function to log in to the POP3 server
void pop3_login(int sockfd, const char *username, const char *password) {
    // Send user command
    char command[MAX_COMMAND_LENGTH];
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);

    // Send pass command
    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
}

// Function to list messages in the mailbox
void list_messages(int sockfd) {
    send_command(sockfd, "LIST");
}

// Function to retrieve a specific message by its number
void retrieve_message(int sockfd, int msg_number) {
    char command[MAX_COMMAND_LENGTH];
    snprintf(command, sizeof(command), "RETR %d", msg_number);
    send_command(sockfd, command);
}

// Function to quit the POP3 session
void pop3_quit(int sockfd) {
    send_command(sockfd, "QUIT");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    // Connect to the POP3 server
    int sockfd = connect_to_pop3_server(hostname);

    // Login to the server
    pop3_login(sockfd, username, password);

    // List messages
    list_messages(sockfd);

    // Example of retrieving the first message
    retrieve_message(sockfd, 1);

    // Quit from server
    pop3_quit(sockfd);

    // Close socket
    close(sockfd);
    
    return 0;
}