//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 993  // For IMAPS
#define BUFFER_SIZE 1024
#define MAX_EMAILS 100

typedef struct {
    char from[100];
    char to[100];
    char subject[150];
    char date[50];
    char body[512];
} Email;

// Function to connect to the email server
int connect_to_server(const char *server_ip) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        return -1;
    }

    // Attempt to connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        return -1;
    }

    return sockfd;
}

// Function to send command to the server
void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
}

// Function to read response from the server
void read_response(int sockfd, char *buffer) {
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null-terminated
}

// Function to fetch emails
void fetch_emails(int sockfd, Email *emails, int *email_count) {
    char buffer[BUFFER_SIZE];

    // Example command to fetch emails (this would need to be adjusted for real protocols)
    send_command(sockfd, "FETCH ALL EMAILS\n");
    read_response(sockfd, buffer);
    
    // For illustration, let's mock storing some emails
    *email_count = 3;

    strcpy(emails[0].from, "alice@example.com");
    strcpy(emails[0].to, "bob@example.com");
    strcpy(emails[0].subject, "Meeting Reminder");
    strcpy(emails[0].date, "2023-10-01");
    strcpy(emails[0].body, "Don't forget about our meeting at 10 AM.");

    strcpy(emails[1].from, "charlie@example.com");
    strcpy(emails[1].to, "bob@example.com");
    strcpy(emails[1].subject, "Dinner Plans");
    strcpy(emails[1].date, "2023-10-02");
    strcpy(emails[1].body, "How about dinner tomorrow at 7 PM?");

    strcpy(emails[2].from, "david@example.com");
    strcpy(emails[2].to, "bob@example.com");
    strcpy(emails[2].subject, "Weekend Trip");
    strcpy(emails[2].date, "2023-10-03");
    strcpy(emails[2].body, "Are you free for a trip this weekend?");
}

// Function to display emails
void display_emails(Email *emails, int email_count) {
    printf("\nFetched Emails:\n");
    for (int i = 0; i < email_count; i++) {
        printf("From: %s\n", emails[i].from);
        printf("To: %s\n", emails[i].to);
        printf("Subject: %s\n", emails[i].subject);
        printf("Date: %s\n", emails[i].date);
        printf("Body: %s\n\n", emails[i].body);
    }
}

int main() {
    const char *server_ip = "192.168.1.10"; // Example server IP
    int sockfd;
    Email emails[MAX_EMAILS];
    int email_count;

    // Step 1: Connect to email server
    sockfd = connect_to_server(server_ip);
    if (sockfd < 0) {
        return EXIT_FAILURE;
    }
    
    // Step 2: Fetch emails
    fetch_emails(sockfd, emails, &email_count);

    // Step 3: Display fetched emails
    display_emails(emails, email_count);

    // Close the socket
    close(sockfd);
    return EXIT_SUCCESS;
}