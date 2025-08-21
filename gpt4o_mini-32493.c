//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define MAX_LEN 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_email(int sockfd, const char *to, const char *subject, const char *body) {
    char buffer[MAX_LEN];

    snprintf(buffer, sizeof(buffer), "TO:%s\nSUBJECT:%s\n\n%s\n", to, subject, body);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        error("Failed to send email");
    }
    printf("Email sent successfully to %s\n", to);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error creating socket");
    }

    // Define the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    char to[MAX_LEN], subject[MAX_LEN], body[MAX_LEN];

    // Take email details from the user
    printf("Enter recipient email: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter email body (end with an empty line):\n");
    char input[MAX_LEN];
    body[0] = '\0'; // Initialize body
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "\n") == 0) // Check for an empty line
            break;
        strcat(body, input);
    }

    // Send the email
    send_email(sockfd, to, subject, body);

    // Close socket
    close(sockfd);
    return 0;
}