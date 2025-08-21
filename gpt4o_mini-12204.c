//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 993  // Default port for IMAPS
#define BUFFER_SIZE 4096
#define MAX_EMAILS 100

typedef struct {
    char subject[128];
    char from[128];
    char date[128];
    char body[BUFFER_SIZE];
} Email;

void clear_buffer(char *buffer, size_t size) {
    for(size_t i = 0; i < size; i++) {
        buffer[i] = '\0';
    }
}

void print_email(Email email) {
    printf("From: %s\n", email.from);
    printf("Subject: %s\n", email.subject);
    printf("Date: %s\n", email.date);
    printf("Body:\n%s\n", email.body);
}

void fetch_emails(int socket, Email *emails, int *email_count) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    clear_buffer(buffer, BUFFER_SIZE);
    
    // Simulating fetching emails
    for (int i = 0; i < *email_count; i++) {
        sprintf(emails[i].from, "user%d@example.com", i);
        sprintf(emails[i].subject, "Subject %d", i);
        sprintf(emails[i].date, "2023-10-01");
        sprintf(emails[i].body, "This is the body of email %d.", i);
    }
}

int connect_to_server(const char *server_ip) {
    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if(inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    return sock;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *server_ip = argv[1];
    int socket_descriptor;
    Email emails[MAX_EMAILS];
    int email_count = MAX_EMAILS;

    socket_descriptor = connect_to_server(server_ip);
    printf("Connected to email server at %s\n", server_ip);

    fetch_emails(socket_descriptor, emails, &email_count);

    printf("\nFetched Emails:\n");

    for (int i = 0; i < email_count; i++) {
        printf("\nEmail %d:\n", i + 1);
        print_email(emails[i]);
    }

    close(socket_descriptor);
    return 0;
}