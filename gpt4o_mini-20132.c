//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110  // Default port for POP3
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
}

void fetch_email_headers(int sockfd) {
    char response[BUFFER_SIZE];

    // Send USER and PASS commands (simplified for demonstration)
    send_command(sockfd, "USER your_email@example.com\r\n", response);
    printf("%s", response);
    send_command(sockfd, "PASS your_password\r\n", response);
    printf("%s", response);

    // Retrieving the list of messages
    send_command(sockfd, "LIST\r\n", response);
    printf("%s", response);

    // Fetching headers from the first N messages
    for (int i = 1; i <= 5; i++) {
        char command[BUFFER_SIZE];
        snprintf(command, BUFFER_SIZE, "RETR %d\r\n", i);
        send_command(sockfd, command, response);
        printf("%s\n", response);
    }

    // Terminating the session gracefully
    send_command(sockfd, "QUIT\r\n", response);
    printf("%s", response);
}

int main() {
    // Mighty little client, to the server we rely,
    char *server_ip = "127.0.0.1";  // Localhost for demonstration
    int sockfd;
    struct sockaddr_in server_addr;

    // Setting the sails, as we venture forth,
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Failed to create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // Ahoy! Connecting to the server yonder,
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // A salutary greeting to the server, my poetry unfolds,
    char response[BUFFER_SIZE];
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Server: %s\n", response); // Server greeting

    // Seek the treasures within the mail, dear explorer,
    fetch_email_headers(sockfd);

    // Close the socket, with gratitude abound,
    close(sockfd);
    return 0;
}