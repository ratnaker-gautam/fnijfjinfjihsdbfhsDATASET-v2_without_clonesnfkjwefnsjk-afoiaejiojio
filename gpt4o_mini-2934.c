//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void handle_server_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    printf("Sent: %s", command);
    handle_server_response(sockfd);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    const char *server_ip = "192.168.1.1"; // Replace with your POP3 server IP
    const char *username = "your_username"; // Replace with your username
    const char *password = "your_password"; // Replace with your password

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Setup server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Connected to the POP3 server at %s:%d\n", server_ip, POP3_PORT);
    handle_server_response(sockfd);

    // Send USER command
    char user_command[BUFFER_SIZE];
    snprintf(user_command, sizeof(user_command), "USER %s\r\n", username);
    send_command(sockfd, user_command);

    // Send PASS command
    char pass_command[BUFFER_SIZE];
    snprintf(pass_command, sizeof(pass_command), "PASS %s\r\n", password);
    send_command(sockfd, pass_command);

    // Send LIST command to list all emails
    send_command(sockfd, "LIST\r\n");

    // Send STAT command to get the number of messages
    send_command(sockfd, "STAT\r\n");

    // Retrieve messages with the RETR command (1 to 3 as an example)
    for (int i = 1; i <= 3; i++) {
        char retr_command[BUFFER_SIZE];
        snprintf(retr_command, sizeof(retr_command), "RETR %d\r\n", i);
        send_command(sockfd, retr_command);
    }

    // Send QUIT command to terminate session
    send_command(sockfd, "QUIT\r\n");

    // Close socket
    close(sockfd);
    printf("Disconnected from the POP3 server\n");

    return EXIT_SUCCESS;
}