//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 110 // Standard POP3 port
#define BUFFER_SIZE 1024
#define MAX_EMAILS 100

typedef struct {
    char sender[100];
    char subject[100];
    char date[50];
} Email;

void printEmail(Email email) {
    printf("From: %s\n", email.sender);
    printf("Subject: %s\n", email.subject);
    printf("Date: %s\n", email.date);
    printf("-----------------------------\n");
}

void listEmails(int sockfd) {
    char buffer[BUFFER_SIZE];
    int emailCount = 0;
    
    // Fetch email list
    send(sockfd, "STAT\r\n", strlen("STAT\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Response: %s\n", buffer);

    // Simulating fetching emails based on POP3 protocol structure
    while (emailCount < MAX_EMAILS) {
        // Simulate receiving an email (In a real scenario we'd fetch these from the server)
        Email email;
        snprintf(email.sender, sizeof(email.sender), "sender%d@example.com", emailCount + 1);
        snprintf(email.subject, sizeof(email.subject), "Subject %d", emailCount + 1);
        snprintf(email.date, sizeof(email.date), "Date %d", emailCount + 1);

        printEmail(email);
        emailCount++;
        
        // Simulate a wait time, e.g., fetching from server
        sleep(1);
    }
}

void connectToServer(char *server) {
    struct sockaddr_in serverAddr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server details
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, server, &serverAddr.sin_addr);

    // Connecting to server
    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    // Example to read server welcome message
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s\n", buffer);

    // Enter your credentials here (this example does not support logging in)
    // If using email operations, send proper commands
    // send(sockfd, "USER your_email\r\n", strlen("USER your_email\r\n"), 0);
    // send(sockfd, "PASS your_password\r\n", strlen("PASS your_password\r\n"), 0);

    listEmails(sockfd);
    
    // Send QUIT command and close the connection
    send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s\n", buffer);

    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <email_server_ip>\n", argv[0]);
        return EXIT_FAILURE;
    }

    connectToServer(argv[1]);

    return EXIT_SUCCESS;
}