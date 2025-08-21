//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFSIZE 1024
#define PORT 110

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *cmd, char *response) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
    read(sockfd, response, BUFSIZE);
}

int main() {
    int sockfd;
    struct sockaddr_in server;
    char buffer[BUFSIZE];
    char *hostname = "pop.mailserver.com"; // Change to your server
    char *username = "your_email@example.com"; // Change to your email
    char *password = "your_password"; // Change to your password

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");
    
    // Define server details
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if (inet_pton(AF_INET, hostname, &server.sin_addr) <= 0)
        error("Invalid address or address not supported");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
        error("Connection Failed");

    // Read server welcome message
    read(sockfd, buffer, BUFSIZE);
    printf("Server: %s", buffer);

    // Send USER command
    sprintf(buffer, "USER %s", username);
    send_command(sockfd, buffer, buffer);
    printf("Server: %s", buffer);
    
    // Send PASS command
    sprintf(buffer, "PASS %s", password);
    send_command(sockfd, buffer, buffer);
    printf("Server: %s", buffer);

    // Send STAT command to get number of messages
    send_command(sockfd, "STAT", buffer);
    printf("Server: %s", buffer);

    // Send LIST command to see all messages
    send_command(sockfd, "LIST", buffer);
    printf("Server: %s\n", buffer);

    // Parse and print email headers
    printf("Fetching email headers...\n");
    char *ptr = buffer;
    while (strncmp(ptr, ".\r\n", 3) != 0) {
        send_command(sockfd, "RETR 1", buffer); // Retrieve the first email message
        printf("Email: %s\n", buffer);
        ptr += strlen(buffer);
        strcpy(buffer, ""); // Clear buffer for next loop
    }

    // Send QUIT command
    send_command(sockfd, "QUIT", buffer);
    printf("Server: %s", buffer);

    // Close the socket
    close(sockfd);
    printf("Connection closed. Have a splendid day!\n");
    return 0;
}