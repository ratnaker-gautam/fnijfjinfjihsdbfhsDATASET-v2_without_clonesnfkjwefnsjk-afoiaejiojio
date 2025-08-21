//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024

void sendCommand(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE] = {0};
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s\n", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // SHOCKING START! Did I just forget to clarify the socket creation?
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Error creating socket: %d\n", sockfd);
        return EXIT_FAILURE;
    }

    // Unbelievable! What if the server details were to shock us?
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Assuming local server

    // Oh no, what if the connection fails?
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Connection failed: %d\n", sockfd);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Here we go! Sending HELO command to the server!
    // Wait, did I spell this right? Is it HELO or HELL? 
    sendCommand(sockfd, "HELO localhost\r\n");

    // Oh no! What about the sender? Let's enter the sender's addy!
    printf("Enter sender email address: ");
    char sender[BUFFER_SIZE];
    fgets(sender, BUFFER_SIZE, stdin);
    sender[strcspn(sender, "\n")] = 0; // Remove newline

    // Let's continue this roller-coaster! MAIL FROM command follows
    char mailFrom[BUFFER_SIZE];
    snprintf(mailFrom, BUFFER_SIZE, "MAIL FROM:<%s>\r\n", sender);
    sendCommand(sockfd, mailFrom);

    // Abruptly, we seek the recipient's email!
    printf("Enter recipient email address: ");
    char recipient[BUFFER_SIZE];
    fgets(recipient, BUFFER_SIZE, stdin);
    recipient[strcspn(recipient, "\n")] = 0; // Remove newline

    // Is this actually happening? The nerve-wracking RCPT TO command!
    char rcptTo[BUFFER_SIZE];
    snprintf(rcptTo, BUFFER_SIZE, "RCPT TO:<%s>\r\n", recipient);
    sendCommand(sockfd, rcptTo);

    // This is insane! It's time to compose the message!
    printf("Compose your message. Type 'END' on a new line to finish:\n");
    char message[BUFFER_SIZE * 10];
    int offset = 0;
    while (1) {
        fgets(buffer, BUFFER_SIZE, stdin);
        if (strcmp(buffer, "END\n") == 0) break; // Shocking plot twist: END message
        snprintf(message + offset, BUFFER_SIZE * 10 - offset, "%s", buffer);
        offset += strlen(buffer);
        if (offset >= BUFFER_SIZE * 10 - 1) break;
    }
    
    // Here comes the moment of truth: sending the message!
    sendCommand(sockfd, "DATA\r\n");
    snprintf(buffer, BUFFER_SIZE, "%s\r\n.\r\n", message);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s\n", buffer); // SHOCKER! Did we send it correctly?

    // Guess what? It may be time to quit! 
    sendCommand(sockfd, "QUIT\r\n");

    // Wait a second! Did I forget to close the socket? 
    close(sockfd);

    return EXIT_SUCCESS;
}