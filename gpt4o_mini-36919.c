//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 143
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

// Function to send command to IMAP server and receive response
void imap_send(int sockfd, const char *command, char *response) {
    // Prepare the command, ensuring to terminate the string properly
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", command);
    
    // Send command to the server
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        error("Error sending command to IMAP server");
    }
    
    // Receive response from the server
    memset(response, 0, BUFFER_SIZE);
    if (recv(sockfd, response, BUFFER_SIZE - 1, 0) < 0) {
        error("Error receiving response from IMAP server");
    }
}

// Function to connect to the IMAP server
int imap_connect(const char *server_address) {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Error opening socket");
    }

    // Prepare server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    
    // Convert server address to binary
    if (inet_pton(AF_INET, server_address, &serv_addr.sin_addr) <= 0) {
        error("Invalid address / Address not supported");
    }
    
    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection to IMAP server failed");
    }

    return sockfd;
}

// Function to authenticate with the IMAP server
void imap_authenticate(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];

    // Send login command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "a001 LOGIN %s %s", username, password);
    imap_send(sockfd, command, response);
    printf("Server Response: %s\n", response);
}

// Function to list mailboxes
void imap_list_mailboxes(int sockfd) {
    char response[BUFFER_SIZE];
    
    // Send list command
    imap_send(sockfd, "a002 LIST \"\" \"*\"", response);
    printf("Mailbox List:\n%s\n", response);
}

int main(int argc, char *argv[]) {
    // Check for proper arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server_address> <username> <password>\n", argv[0]);
        exit(1);
    }

    const char *server_address = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    // Connect to the IMAP server
    int sockfd = imap_connect(server_address);

    // Receive the initial greeting from the server
    char response[BUFFER_SIZE];
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Server Response: %s\n", response);

    // Authenticate with the server
    imap_authenticate(sockfd, username, password);

    // List mailboxes after successful authentication
    imap_list_mailboxes(sockfd);

    // Close the connection
    close(sockfd);
    return 0;
}