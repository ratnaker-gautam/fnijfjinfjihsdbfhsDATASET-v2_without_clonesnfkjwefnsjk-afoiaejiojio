//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 993 // IMAP over SSL port
#define BUFFER_SIZE 4096

// Function prototypes
void connect_to_imap_server(const char *server);
void send_command(int sock, const char *command);
void receive_response(int sock);
void fetch_emails(int sock);

int main() {
    const char *imap_server = "imap.example.com"; // Replace with your IMAP server
    connect_to_imap_server(imap_server);
    return 0;
}

void connect_to_imap_server(const char *server) {
    struct sockaddr_in server_addr;
    int sock;

    // Creating socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    // Connect to the IMAP server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s on port %d.\n", server, PORT);
    
    // Handshake with IMAP server
    receive_response(sock);
    
    // Fetch emails
    fetch_emails(sock);

    // Close socket
    close(sock);
}

void send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
    printf("Sent Command: %s", command);
}

void receive_response(int sock) {
    char buffer[BUFFER_SIZE] = {0};
    int valread = read(sock, buffer, BUFFER_SIZE - 1);
    if (valread < 0) {
        perror("Read error");
    } 
    buffer[valread] = '\0'; // Null-terminate the string
    printf("Response: %s", buffer);
}

void fetch_emails(int sock) {
    char *username = "your_email@example.com"; // Replace with your email
    char *password = "your_password"; // Replace with your password
    char command[BUFFER_SIZE];

    // Authenticate
    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", username, password);
    send_command(sock, command);
    receive_response(sock);

    // Select INBOX
    snprintf(command, sizeof(command), "A002 SELECT INBOX\r\n");
    send_command(sock, command);
    receive_response(sock);
    
    // Fetch the number of messages
    snprintf(command, sizeof(command), "A003 SEARCH ALL\r\n");
    send_command(sock, command);
    receive_response(sock);

    snprintf(command, sizeof(command), "A004 LOGOUT\r\n");
    send_command(sock, command);
    receive_response(sock);
    
    printf("Logged out successfully.\n");
}