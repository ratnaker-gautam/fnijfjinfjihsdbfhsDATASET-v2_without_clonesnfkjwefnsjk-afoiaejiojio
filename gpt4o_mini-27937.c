//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024
#define MAX_EMAILS 100

struct Email {
    char from[100];
    char to[100];
    char subject[200];
    char date[50];
    char body[BUFFER_SIZE];
};

struct Email emails[MAX_EMAILS];
int email_count = 0;

void clearBuffer() {
    while (getchar() != '\n');
}

void printEmail(struct Email email) {
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Date: %s\n", email.date);
    printf("Body:\n%s\n\n", email.body);
}

void listEmails() {
    if (email_count == 0) {
        printf("No emails available.\n");
        return;
    }
    for (int i = 0; i < email_count; i++) {
        printf("Email %d:\n", i + 1);
        printEmail(emails[i]);
    }
}

void receiveEmail(int sock) {
    char buffer[BUFFER_SIZE];
    while (1) {
        // Receive email header
        int received = recv(sock, buffer, sizeof(buffer), 0);
        if (received <= 0) {
            printf("No more emails or error.\n");
            break;
        }

        // Process the email header
        struct Email email;
        sscanf(buffer, "From: %99s\nTo: %99s\nSubject: %199[^\n]\nDate: %49[^\n]\n",
               email.from, email.to, email.subject, email.date);
        strcpy(email.body, buffer + strlen(email.from) + strlen(email.to) +
               strlen(email.subject) + strlen(email.date) + 4);
        
        // Store the email
        if (email_count < MAX_EMAILS) {
            emails[email_count++] = email;
            printf("Email received: %s\n", email.subject);
        } else {
            printf("Email storage full, unable to receive more emails.\n");
        }
    }
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char server_ip[16];
    
    printf("Enter the server IP address: ");
    scanf("%15s", server_ip);
    clearBuffer();

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Connected to email server at %s:%d\n", server_ip, SERVER_PORT);
    
    receiveEmail(sock);
    
    // List all received emails
    printf("Listing received emails:\n");
    listEmails();

    // Cleanup
    close(sock);
    return 0;
}