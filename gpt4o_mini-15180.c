//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to send a command and check the server response 
void send_command(int sock, const char *cmd, char *response) {
    write(sock, cmd, strlen(cmd));
    write(sock, "\r\n", 2); // POP3 commands must end with CRLF

    // Read response
    int bytes_read = read(sock, response, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        error("Failed to read from socket");
    }
    response[bytes_read] = '\0'; // Null-terminate the response
    printf("Server response: %s", response);
}

// Function to connect to the POP3 server
int connect_to_server(const char *server_ip) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error("Error creating socket");
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    if (inet_pton(AF_INET, server_ip, &server_address.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error("Connection failed");
    }

    return sock;
}

int main() {
    char server_ip[16];
    char username[50];
    char password[50];
    char response[BUFFER_SIZE];
    
    printf("Enter POP3 server IP: ");
    scanf("%15s", server_ip);
    
    int sock = connect_to_server(server_ip);
    
    // Read server greeting
    read(sock, response, BUFFER_SIZE - 1);
    printf("Server: %s", response);
    
    // User Authentication
    printf("Enter username: ");
    scanf("%49s", username);
    
    char cmd[100];
    snprintf(cmd, sizeof(cmd), "USER %s", username);
    send_command(sock, cmd, response);
    
    printf("Enter password: ");
    scanf("%49s", password);
    snprintf(cmd, sizeof(cmd), "PASS %s", password);
    send_command(sock, cmd, response);
    
    // Get the list of messages
    send_command(sock, "LIST", response);
    
    // Read each email's UID
    int uid;
    printf("\nAvailable emails:\n");
    while (sscanf(response, "+OK %d", &uid) == 1) {
        printf("Message UID: %d\n", uid);
        // Get the next line which consists of message IDs
        read(sock, response, BUFFER_SIZE - 1);
    }
    
    // Fetch an email by UID
    printf("Enter message UID to fetch: ");
    scanf("%d", &uid);
    snprintf(cmd, sizeof(cmd), "RETR %d", uid);
    send_command(sock, cmd, response);
    
    close(sock);
    return 0;
}