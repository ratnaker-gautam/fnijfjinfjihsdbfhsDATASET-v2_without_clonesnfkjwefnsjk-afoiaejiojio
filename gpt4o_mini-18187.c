//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER "imap.example.com"
#define PORT 993
#define USERNAME "you@example.com"
#define PASSWORD "yourpassword"
#define BUFFER_SIZE 1024

void connect_to_server(int *sockfd, struct sockaddr_in *server_address);

void login(int sockfd);
void fetch_emails(int sockfd);
void print_email(const char *email_data);
void send_command(int sockfd, const char *cmd, char *response);

int main() {
    int sockfd;
    struct sockaddr_in server_address;

    // Connect to the email server
    connect_to_server(&sockfd, &server_address);

    // Login to the email account
    login(sockfd);

    // Fetch emails
    fetch_emails(sockfd);

    // Close the connection
    close(sockfd);
    return 0;
}

void connect_to_server(int *sockfd, struct sockaddr_in *server_address) {
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    bzero(server_address, sizeof(*server_address));
    server_address->sin_family = AF_INET;
    server_address->sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_address->sin_addr);

    if (connect(*sockfd, (struct sockaddr *)server_address, sizeof(*server_address)) < 0) {
        perror("Connection failed");
        close(*sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to email server: %s\n", SERVER);
}

void login(int sockfd) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    sprintf(command, "LOGIN %s %s\n", USERNAME, PASSWORD);
    send_command(sockfd, command, response);

    if (strstr(response, "OK") != NULL) {
        printf("Login successful!\n");
    } else {
        printf("Login failed: %s\n", response);
        exit(EXIT_FAILURE);
    }
}

void fetch_emails(int sockfd) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    sprintf(command, "FETCH *\n");
    send_command(sockfd, command, response);
    printf("Fetching emails...\n");

    // Simulate parsing and printing emails
    char *email_start = strtok(response, "\n");
    while (email_start != NULL) {
        print_email(email_start);
        email_start = strtok(NULL, "\n");
    }
}

void print_email(const char *email_data) {
    printf("Email: %s\n", email_data);
}

void send_command(int sockfd, const char *cmd, char *response) {
    write(sockfd, cmd, strlen(cmd));
    read(sockfd, response, BUFFER_SIZE);
}