//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define POP3_PORT 110

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void pop3_command(int sockfd, const char *cmd) {
    if (send(sockfd, cmd, strlen(cmd), 0) < 0) {
        error("Send failed");
    }
    char buffer[MAX_BUFFER];
    memset(buffer, 0, MAX_BUFFER);
    if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) < 0) {
        error("Receive failed");
    }
    printf("%s", buffer);
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[MAX_BUFFER];

    snprintf(command, sizeof(command), "USER %s\r\n", username);
    pop3_command(sockfd, command);
    
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    pop3_command(sockfd, command);
}

void retrieve_mail(int sockfd) {
    char command[MAX_BUFFER];
    snprintf(command, sizeof(command), "LIST\r\n");
    pop3_command(sockfd, command);
    
    snprintf(command, sizeof(command), "RETR 1\r\n"); // Retrieving only the first email for simplicity
    pop3_command(sockfd, command);
}

void shape_shift(const char* email) {
    int len = strlen(email);
    for (int i = 0; i < len; i++) {
        printf("%c", email[i]);
        fflush(stdout);
        usleep(100000); // Create a typing effect
    }
    printf("\n");
}

int main() {
    int sockfd;
    struct sockaddr_in server;
    const char *host = "pop.yourmailserver.com"; // Replace with actual mail server
    const char *username = "your_username";       // Replace with your username
    const char *password = "your_password";       // Replace with your password

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Could not create socket");
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);

    if (inet_pton(AF_INET, host, &server.sin_addr) <= 0) {
        error("Invalid address / Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Connection failed");
    }

    printf("Connected to the POP3 server.\n");

    char buffer[MAX_BUFFER];
    memset(buffer, 0, MAX_BUFFER);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    authenticate(sockfd, username, password);

    retrieve_mail(sockfd);

    // Simulate a shape-shifting display for the email body
    const char *emailBody = "\nThis is a sample email content to demonstrate the shape-shifting effect.";
    shape_shift(emailBody);

    pop3_command(sockfd, "QUIT\r\n"); // Properly close the connection
    close(sockfd);
    return 0;
}