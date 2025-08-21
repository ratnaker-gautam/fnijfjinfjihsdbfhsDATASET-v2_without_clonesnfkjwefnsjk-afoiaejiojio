//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 1024
#define SERVER_ADDRESS "imap.example.com" // Replace with your IMAP server

void error(const char *message) {
    perror(message);
    exit(1);
}

int create_socket() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error("Could not create socket");
    }
    return sock;
}

void connect_to_server(int sock, const char *server_address) {
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(IMAP_PORT);
    server.sin_addr.s_addr = inet_addr(server_address);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Connection to IMAP server failed");
    }
}

void send_command(int sock, const char *command) {
    if (send(sock, command, strlen(command), 0) < 0) {
        error("Failed to send command");
    }
}

void receive_response(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    int bytes_received = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0) {
        error("Failed to receive response");
    }

    printf("Server Response: %s\n", buffer);
}

void login(int sock, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    snprintf(command, BUFFER_SIZE, "a001 LOGIN %s %s\r\n", username, password);
    send_command(sock, command);
    receive_response(sock);
}

void list_mailboxes(int sock) {
    send_command(sock, "a002 LIST \"\" \"*\"\r\n");
    receive_response(sock);
}

void fetch_email(int sock, const char *mailbox, const char *email_id) {
    char command[BUFFER_SIZE];
    snprintf(command, BUFFER_SIZE, "a003 FETCH %s BODY[]\r\n", email_id);
    send_command(sock, command);
    receive_response(sock);
}

void logout(int sock) {
    send_command(sock, "a004 LOGOUT\r\n");
    receive_response(sock);
    close(sock);
}

int main() {
    int sock = create_socket();
    connect_to_server(sock, SERVER_ADDRESS);

    char username[100];
    char password[100];
    printf("Enter your username: ");
    fgets(username, 100, stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline

    printf("Enter your password: ");
    fgets(password, 100, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline

    login(sock, username, password);
    list_mailboxes(sock);

    char mailbox[100] = "INBOX"; // Default mailbox
    char email_id[10];
    printf("Enter email ID to fetch from mailbox %s: ", mailbox);
    fgets(email_id, 10, stdin);
    email_id[strcspn(email_id, "\n")] = 0; // Remove newline

    fetch_email(sock, mailbox, email_id);

    logout(sock);
    return 0;
}