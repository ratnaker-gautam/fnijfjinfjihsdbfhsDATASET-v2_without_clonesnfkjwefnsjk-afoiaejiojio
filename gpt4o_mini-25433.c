//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int pop3_authenticate(int sockfd, const char *user, const char *pass) {
    char buffer[BUFFER_SIZE];
    
    // Read server greeting
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Send USER command
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", user);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Send PASS command
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", pass);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Check for successful authentication
    return (strncmp(buffer, "+OK", 3) == 0);
}

void list_messages(int sockfd) {
    char buffer[BUFFER_SIZE];
    
    // Send LIST command
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Continue to read the list
    while (strstr(buffer, ".") == NULL) {
        recv(sockfd, buffer, BUFFER_SIZE, 0);
        printf("%s", buffer);
    }
}

void retrieve_message(int sockfd, int msg_num) {
    char buffer[BUFFER_SIZE];

    // Send RETR command
    snprintf(buffer, sizeof(buffer), "RETR %d\r\n", msg_num);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Continue to read until the end of message
    while (strstr(buffer, ".") == NULL) {
        recv(sockfd, buffer, BUFFER_SIZE, 0);
        printf("%s", buffer);
    }
}

void delete_message(int sockfd, int msg_num) {
    char buffer[BUFFER_SIZE];

    // Send DELE command
    snprintf(buffer, sizeof(buffer), "DELE %d\r\n", msg_num);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);
}

void quit_connection(int sockfd) {
    char buffer[BUFFER_SIZE];

    // Send QUIT command
    send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <user> <password>\n", argv[0]);
        return 1;
    }

    const char *server = argv[1];
    const char *user = argv[2];
    const char *pass = argv[3];

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Unable to create socket");
    }

    // Set up server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    // Connect to POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Authenticate with the server
    if (pop3_authenticate(sockfd, user, pass)) {
        printf("Authentication successful!\n");

        // List messages
        list_messages(sockfd);

        // Example: Retrieve first message
        printf("Retrieving first message:\n");
        retrieve_message(sockfd, 1);
        
        // Example: Delete first message (uncomment if needed)
        // printf("Deleting first message:\n");
        // delete_message(sockfd, 1);

        // Close the connection
        quit_connection(sockfd);
    } else {
        printf("Authentication failed.\n");
    }

    // Clean up
    close(sockfd);
    return 0;
}