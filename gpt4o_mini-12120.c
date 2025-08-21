//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define MAX_BUFF 4096
#define IMAP_PORT 993
#define IMAP_SERVER "imap.example.com"

// Struct for managing IMAP connection
typedef struct {
    int socket;
    struct sockaddr_in server;
    char username[100];
    char password[100];
    char buffer[MAX_BUFF];
} IMAP_Client;

void initialize_client(IMAP_Client *client, const char *username, const char *password) {
    client->socket = -1;
    strcpy(client->username, username);
    strcpy(client->password, password);
}

void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void async_connect(IMAP_Client *client) {
    client->socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client->socket < 0) handle_error("Socket creation failed");

    client->server.sin_family = AF_INET;
    client->server.sin_port = htons(IMAP_PORT);
    client->server.sin_addr.s_addr = inet_addr("93.184.216.34"); // Example IP for illustration

    if (connect(client->socket, (struct sockaddr *)&client->server, sizeof(client->server)) < 0) {
        close(client->socket);
        handle_error("Connection failed");
    }

    printf("Connected to IMAP server.\n");
}

void send_async(IMAP_Client *client, const char *message) {
    send(client->socket, message, strlen(message), 0);
    printf("Sent: %s\n", message);
}

void receive_async(IMAP_Client *client) {
    memset(client->buffer, 0, MAX_BUFF);
    int bytes = recv(client->socket, client->buffer, MAX_BUFF - 1, 0);
    
    if (bytes < 0) {
        handle_error("Receive failed");
    }
    
    printf("Received: %s\n", client->buffer);
}

void authenticate(IMAP_Client *client) {
    char command[MAX_BUFF];
    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", client->username, client->password);
    send_async(client, command);
    receive_async(client);
}

void fetch_emails(IMAP_Client *client) {
    char *fetch_command = "A002 SELECT INBOX\r\n";
    send_async(client, fetch_command);
    receive_async(client);
    
    char *email_list_command = "A003 FETCH 1:* (ENVELOPE)\r\n";
    send_async(client, email_list_command);
    receive_async(client);
}

void close_connection(IMAP_Client *client) {
    char *logout_command = "A004 LOGOUT\r\n";
    send_async(client, logout_command);
    receive_async(client);
    
    close(client->socket);
    printf("Disconnected from IMAP server.\n");
}

int main() {
    IMAP_Client client;
    initialize_client(&client, "user@example.com", "yourpassword");
    
    async_connect(&client);
    authenticate(&client);
    fetch_emails(&client);
    close_connection(&client);
    
    return 0;
}