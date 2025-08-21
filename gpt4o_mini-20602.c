//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 110
#define BUFFER_SIZE 1024

void pop3_send(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
}

void pop3_receive(int sockfd, char *buffer) {
    recv(sockfd, buffer, BUFFER_SIZE, 0);
}

void trim_newline(char *str) {
    str[strcspn(str, "\r\n")] = 0;
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    const char *server = "pop.your-email-provider.com";
    const char *username = "your_email@example.com";
    const char *password = "yourpassword";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IPv4 addresses from text to binary form
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        return 1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        return 1;
    }

    // Receive server greeting
    pop3_receive(sockfd, buffer);
    printf("Server: %s\n", buffer);
    
    // Authenticate user
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s\r\n", username);
    pop3_send(sockfd, command);
    pop3_receive(sockfd, buffer);
    printf("Response: %s\n", buffer);
    
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    pop3_send(sockfd, command);
    pop3_receive(sockfd, buffer);
    printf("Response: %s\n", buffer);

    // List messages
    pop3_send(sockfd, "LIST\r\n");
    pop3_receive(sockfd, buffer);
    printf("Response: %s\n", buffer);

    // Parse response for message list
    while (1) {
        pop3_receive(sockfd, buffer);
        if (strstr(buffer, ".") != NULL) {
            break; // End of LIST
        }
        trim_newline(buffer);
        printf("Message: %s\n", buffer);
    }

    // Retrieve individual messages (for simplicity, getting first message)
    snprintf(command, sizeof(command), "RETR 1\r\n");
    pop3_send(sockfd, command);
    pop3_receive(sockfd, buffer);
    printf("Response: %s\n", buffer);

    while (1) {
        pop3_receive(sockfd, buffer);
        if (strstr(buffer, ".") != NULL) {
            break; // End of message
        }
        printf("%s\n", buffer);
    }

    // Logout
    pop3_send(sockfd, "QUIT\r\n");
    pop3_receive(sockfd, buffer);
    printf("Response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}