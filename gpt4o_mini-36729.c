//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 143
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
}

void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("%s", buffer);      // Print the server response
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    const char *imap_server = "imap.example.com"; // Change to your IMAP server
    const char *username = "user@example.com";     // Change to your username
    const char *password = "yourpassword";          // Change to your password

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, imap_server, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to the server");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    read_response(sockfd); // Read server greeting

    // Authenticates using LOGIN command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", username, password);
    send_command(sockfd, command);
    read_response(sockfd);

    // List available mailboxes
    snprintf(command, sizeof(command), "A002 LIST \"\" \"*\"\r\n");
    send_command(sockfd, command);
    read_response(sockfd);

    // Check the number of messages in the INBOX
    snprintf(command, sizeof(command), "A003 SELECT \"INBOX\"\r\n");
    send_command(sockfd, command);
    read_response(sockfd);

    // Close the connection
    snprintf(command, sizeof(command), "A004 LOGOUT\r\n");
    send_command(sockfd, command);
    read_response(sockfd);

    close(sockfd);
    return 0;
}