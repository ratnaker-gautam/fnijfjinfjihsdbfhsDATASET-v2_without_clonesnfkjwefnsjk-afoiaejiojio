//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define SERVER "imap.example.com" // Change to your IMAP server
#define PORT 993                   // IMAP over SSL port
#define BUFFER_SIZE 1024           // Buffer size for messages

// Function to connect to the IMAP server
int connect_to_server(const char *server, int port) {
    int sock;
    struct sockaddr_in server_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return -1;
    }

    return sock;
}

// Function to send and receive data from the server
void communicate_with_server(int sock, const char *command, char *response) {
    send(sock, command, strlen(command), 0);
    recv(sock, response, BUFFER_SIZE, 0);
}

// Function to send an IMAP LOGIN command
void imap_login(int sock, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    sprintf(command, "A001 LOGIN \"%s\" \"%s\"\r\n", username, password);
    communicate_with_server(sock, command, response);
    printf("Response: %s\n", response);
}

// Function to fetch and print the statistics of mailboxes
void fetch_mailbox_stats(int sock) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Fetch the list of mailboxes
    strcpy(command, "A002 LIST \"\" \"*\"\r\n");
    communicate_with_server(sock, command, response);
    printf("Mailboxes:\n%s\n", response);
}

// Function to logout from the IMAP server
void imap_logout(int sock) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    strcpy(command, "A003 LOGOUT\r\n");
    communicate_with_server(sock, command, response);
    printf("Response: %s\n", response);
}

int main() {
    const char *username = "your_email@example.com"; // Your email
    const char *password = "your_password";           // Your password
    int sock;

    sock = connect_to_server(SERVER, PORT);
    if (sock < 0) {
        return EXIT_FAILURE;
    }

    imap_login(sock, username, password);
    fetch_mailbox_stats(sock);
    imap_logout(sock);

    close(sock);
    return EXIT_SUCCESS;
}