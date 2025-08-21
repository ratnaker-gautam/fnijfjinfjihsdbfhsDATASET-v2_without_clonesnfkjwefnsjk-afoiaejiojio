//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 110 // Default POP3 port
#define MAX_EMAILS 100

typedef struct {
    char id[32];
    char subject[128];
    char from[128];
} EmailHeader;

void connect_to_server(int *sockfd, const char *hostname) {
    struct sockaddr_in server_addr;
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        exit(EXIT_FAILURE);
    }
}

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

void fetch_email_headers(int sockfd, EmailHeader *emails, int *count) {
    char response[BUFFER_SIZE];
    send_command(sockfd, "USER yourusername", response);
    send_command(sockfd, "PASS yourpassword", response);
    send_command(sockfd, "LIST", response);

    // Parse the response for emails
    char *line = strtok(response, "\r\n");
    while (line != NULL && strncmp(line, "+OK", 3) != 0) {
        char email_id[10];
        sscanf(line, "%s", email_id);
        snprintf(emails[*count].id, sizeof(emails[*count].id), "%s", email_id);

        char fetch_command[64];
        snprintf(fetch_command, sizeof(fetch_command), "TOP %s 0", email_id);
        send_command(sockfd, fetch_command, response);

        // Simple parsing for example
        char *subject_line = strstr(response, "Subject:");
        if (subject_line) {
            sscanf(subject_line, "Subject: %[^\r\n]", emails[*count].subject);
        }

        char *from_line = strstr(response, "From:");
        if (from_line) {
            sscanf(from_line, "From: %[^\r\n]", emails[*count].from);
        }

        (*count)++;
        line = strtok(NULL, "\r\n");
    }

    send_command(sockfd, "QUIT", response);
}

void display_email_headers(const EmailHeader *emails, int count) {
    printf("\n---- Email Headers ----\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %s\n", emails[i].id);
        printf("Subject: %s\n", emails[i].subject);
        printf("From: %s\n", emails[i].from);
        printf("-----------------------\n");
    }
}

int main() {
    int sockfd;
    EmailHeader emails[MAX_EMAILS];
    int email_count = 0;

    const char *hostname = "pop.yourserver.com"; // Replace with your POP3 server

    printf("Connecting to POP3 server: %s\n", hostname);
    connect_to_server(&sockfd, hostname);

    fetch_email_headers(sockfd, emails, &email_count);
    
    display_email_headers(emails, email_count);

    close(sockfd);
    return 0;
}