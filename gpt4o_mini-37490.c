//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER "imap.example.com"
#define PORT 993
#define BUFFER_SIZE 1024

// Function to create a socket connection to the server
int create_socket(const char *server, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function for sending commands to the IMAP server
void send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
    send(socket, "\r\n", 2, 0); // IMAP commands must end with CRLF
}

// Function to receive response from the IMAP server
void receive_response(int socket) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int received = recv(socket, buffer, BUFFER_SIZE - 1, 0);
        if (received <= 0) {
            perror("Error receiving data");
            break;
        }
        printf("%s", buffer);
        if (strstr(buffer, "OK") != NULL || strstr(buffer, "NO") != NULL) {
            break;
        }
    }
}

// Function to login to the IMAP server
void login(int socket, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "A001 LOGIN %s %s", username, password);
    send_command(socket, command);
    receive_response(socket);
}

// Function to select a mailbox
void select_mailbox(int socket, const char *mailbox) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "A002 SELECT \"%s\"", mailbox);
    send_command(socket, command);
    receive_response(socket);
}

// Function to fetch the list of messages
void fetch_messages(int socket) {
    send_command(socket, "A003 FETCH 1:* (ENVELOPE)");
    receive_response(socket);
}

// Function to logout from the IMAP server
void logout(int socket) {
    send_command(socket, "A004 LOGOUT");
    receive_response(socket);
    close(socket);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <username> <password> <mailbox>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *username = argv[1];
    const char *password = argv[2];
    const char *mailbox = argv[3];

    // Step 1: Create a socket connection to the IMAP server
    int socket = create_socket(SERVER, PORT);
    
    // Step 2: Login to the server
    login(socket, username, password);

    // Step 3: Select the specified mailbox
    select_mailbox(socket, mailbox);

    // Step 4: Fetch and display messages
    fetch_messages(socket);

    // Step 5: Logout from the server
    logout(socket);
    
    return EXIT_SUCCESS;
}