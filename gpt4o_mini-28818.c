//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_BUFFER 1024
#define SERVER "pop.example.com"
#define PORT 110

typedef struct {
    int socket;
    char username[50];
    char password[50];
} Pop3Client;

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(Pop3Client *client, const char *command) {
    if (send(client->socket, command, strlen(command), 0) < 0) {
        error("Failed to send command");
    }
}

char* receive_response(Pop3Client *client) {
    static char buffer[MAX_BUFFER];
    memset(buffer, 0, sizeof(buffer));
    if (recv(client->socket, buffer, sizeof(buffer) - 1, 0) < 0) {
        error("Failed to receive response");
    }
    return buffer;
}

void login(Pop3Client *client) {
    char command[MAX_BUFFER];
    
    snprintf(command, sizeof(command), "USER %s\r\n", client->username);
    send_command(client, command);
    printf("Sent: %s", command);
    
    printf("Received: %s", receive_response(client));
    
    snprintf(command, sizeof(command), "PASS %s\r\n", client->password);
    send_command(client, command);
    printf("Sent: %s", command);
    
    printf("Received: %s", receive_response(client));
}

void list_emails(Pop3Client *client) {
    send_command(client, "LIST\r\n");
    printf("Sent: LIST\r\n");
    
    char *response = receive_response(client);
    printf("Received: %s", response);
}

void retrieve_email(Pop3Client *client, int email_number) {
    char command[MAX_BUFFER];
    
    snprintf(command, sizeof(command), "RETR %d\r\n", email_number);
    send_command(client, command);
    printf("Sent: %s", command);
    
    char *response = receive_response(client);
    printf("Received Email %d: %s", email_number, response);
}

void quit(Pop3Client *client) {
    send_command(client, "QUIT\r\n");
    printf("Sent: QUIT\r\n");
    
    char *response = receive_response(client);
    printf("Received: %s", response);
    
    close(client->socket);
    printf("Connection closed.\n");
}

int main() {
    Pop3Client client;
    strcpy(client.username, "user@example.com");
    strcpy(client.password, "password123");

    struct sockaddr_in server_address;

    // Create socket
    client.socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client.socket < 0) {
        error("Failed to create socket");
    }

    // Configure server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("YOUR_SERVER_IP"); // Change to actual POP3 server IP

    // Connect to the server
    if (connect(client.socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        error("Connection failed");
    }

    printf("Connected to POP3 server\n");
    
    // Check server greeting
    printf("Received: %s", receive_response(&client));

    // Log in to the server
    login(&client);
    
    // List emails
    list_emails(&client);
    
    // Retrieve a specific email
    retrieve_email(&client, 1); // Let's retrieve the first email

    // Exit gracefully
    quit(&client);
    
    return 0;
}