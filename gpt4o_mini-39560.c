//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 993
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

void connect_to_imap(const char *server) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sockfd < 0) {
        fprintf(stderr, "Oh! The socket creation failed, like a love story left untold.\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "The address is not valid, like a heart broken by distance.\n");
        exit(EXIT_FAILURE);
    }
    
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Connection failed, as if fate denied our union.\n");
        exit(EXIT_FAILURE);
    }

    char response[BUFFER_SIZE];
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Greeting from Server: %s\n", response);

    char command[BUFFER_SIZE];
    
    // Send authentication command
    sprintf(command, "A001 LOGIN user@example.com password\r\n");
    send_command(sockfd, command, response);
    printf("Authentication: %s\n", response);
    
    // Select an mailbox
    sprintf(command, "A002 SELECT INBOX\r\n");
    send_command(sockfd, command, response);
    printf("Mail Folder Selected: %s\n", response);

    // Fetch some messages
    sprintf(command, "A003 FETCH 1:* (ENVELOPE)\r\n");
    send_command(sockfd, command, response);
    printf("Fetching Messages: %s\n", response);

    // A final graceful goodbye to the server
    sprintf(command, "A004 LOGOUT\r\n");
    send_command(sockfd, command, response);
    printf("Logging out: %s\n", response);
    
    close(sockfd);
    printf("Connection closed, like the last page of a dear love letter.\n");
}

int main() {
    const char *imap_server = "imap.example.com"; // Replace with actual IMAP server
    printf("Connecting to IMAP server...\n");
    
    connect_to_imap(imap_server);
    
    printf("Our love may be digital, but the connection is heartfelt.\n");
    return 0;
}