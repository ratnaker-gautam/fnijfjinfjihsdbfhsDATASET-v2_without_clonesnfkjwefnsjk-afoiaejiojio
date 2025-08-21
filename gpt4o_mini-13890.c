//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 4096

// Function to create a secure connection to the IMAP server
int create_connection(const char *server, int port) {
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Unable to connect to server");
        close(sock);
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to send a command to the IMAP server and receive a response
void send_command(int sock, const char *command, char *response) {
    send(sock, command, strlen(command), 0);
    send(sock, "\r\n", 2, 0);

    recv(sock, response, BUFFER_SIZE, 0);
}

// Function to secure authentication
void authenticate(int sock, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "A001 LOGIN %s %s", username, password);
    
    send_command(sock, buffer, buffer);
    printf("Server Response: %s\n", buffer);
}

// Function to fetch the list of mailboxes
void fetch_mailboxes(int sock) {
    char buffer[BUFFER_SIZE];
    
    send_command(sock, "A002 LIST \"\" \"*\"", buffer);
    printf("Mailboxes:\n%s\n", buffer);
}

// Function to fetch messages
void fetch_messages(int sock) {
    char buffer[BUFFER_SIZE];
    
    send_command(sock, "A003 SELECT INBOX", buffer);
    printf("Select Response: %s\n", buffer);
    
    send_command(sock, "A004 FETCH 1:* (UID RFC822)", buffer);
    printf("Fetched Messages:\n%s\n", buffer);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <IMAP_server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    // Create a secure connection to the IMAP server
    int sock = create_connection(server, IMAP_PORT);
    printf("Connected to IMAP server at %s:%d\n", server, IMAP_PORT);

    // Authenticate to the IMAP server
    authenticate(sock, username, password);

    // Fetch and display mailboxes
    fetch_mailboxes(sock);

    // Fetch and display messages from the inbox
    fetch_messages(sock);

    // Close the socket
    close(sock);
    return 0;
}