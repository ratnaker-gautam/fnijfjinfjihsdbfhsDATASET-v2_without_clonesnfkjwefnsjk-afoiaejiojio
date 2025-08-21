//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 993
#define BUFFER_SIZE 1024

typedef struct {
    char username[100];
    char password[100];
    char hostname[100];
} Credentials;

void clear_buffer(char *buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = 0;
    }
}

int create_socket(const char* hostname) {
    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

void send_command(int sockfd, const char* command) {
    send(sockfd, command, strlen(command), 0);
}

void receive_response(int sockfd, char *buffer) {
    clear_buffer(buffer, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
}

void authenticate(int sockfd, Credentials creds) {
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", creds.username, creds.password);
    send_command(sockfd, command);
    receive_response(sockfd, buffer);

    if (strstr(buffer, "OK")) {
        printf("Authenticated successfully.\n");
    } else {
        printf("Authentication failed: %s\n", buffer);
        exit(EXIT_FAILURE);
    }
}

void fetch_mail(int sockfd) {
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Here we select the mailbox to fetch emails from
    snprintf(command, sizeof(command), "A002 SELECT INBOX\r\n");
    send_command(sockfd, command);
    receive_response(sockfd, buffer);
    printf("Mail Folder Selected: %s\n", buffer);
    
    // Now we fetch a list of messages
    snprintf(command, sizeof(command), "A003 FETCH 1:* (FLAGS SUBJECT)\r\n");
    send_command(sockfd, command);
    receive_response(sockfd, buffer);

    printf("Fetching emails:\n%s\n", buffer);

    // Could further parse the response for specific email details
}

int main() {
    Credentials creds;

    // In the spirit of Holmes, let's strive to gather the necessary information
    printf("Enter IMAP server hostname (e.g., imap.example.com): ");
    fgets(creds.hostname, sizeof(creds.hostname), stdin);
    creds.hostname[strcspn(creds.hostname, "\n")] = 0;  // Remove newline

    printf("Enter your username: ");
    fgets(creds.username, sizeof(creds.username), stdin);
    creds.username[strcspn(creds.username, "\n")] = 0;  // Remove newline

    printf("Enter your password: ");
    fgets(creds.password, sizeof(creds.password), stdin);
    creds.password[strcspn(creds.password, "\n")] = 0;  // Remove newline

    printf("Connecting to %s...\n", creds.hostname);
    int sockfd = create_socket(creds.hostname);

    // The game is afoot!
    authenticate(sockfd, creds);
    fetch_mail(sockfd);

    // Concluding our investigation
    close(sockfd);
    return 0;
}