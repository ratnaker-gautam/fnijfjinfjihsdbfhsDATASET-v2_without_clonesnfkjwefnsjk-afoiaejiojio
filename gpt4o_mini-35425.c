//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER "imap.example.com"
#define PORT 993
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
    send(sock, "\r\n", 2, 0);
}

void receive_response(int sock, char *buffer, size_t size) {
    memset(buffer, 0, size);
    recv(sock, buffer, size - 1, 0);
    printf("Server Response:\n%s\n", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    printf("Welcome to the IMAP Client!\nAttempting to connect to %s on port %d...\n", SERVER, PORT);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) error("Failed to create socket!");

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) error("Connection failed!");

    printf("Connected!\n");

    receive_response(sock, buffer, BUFFER_SIZE);

    // Login sequence
    const char *username = "your_email@example.com";
    const char *password = "your_password";
    
    // Send LOGIN command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "A001 LOGIN %s %s", username, password);
    printf("Sending command: %s\n", command);
    send_command(sock, command);
    receive_response(sock, buffer, BUFFER_SIZE);

    // Fetch mailbox list
    strcpy(command, "A002 LIST \"\" \"*\"");
    printf("Sending command: %s\n", command);
    send_command(sock, command);
    receive_response(sock, buffer, BUFFER_SIZE);

    // Select inbox
    strcpy(command, "A003 SELECT \"INBOX\"");
    printf("Sending command: %s\n", command);
    send_command(sock, command);
    receive_response(sock, buffer, BUFFER_SIZE);

    // Fetch messages
    strcpy(command, "A004 FETCH 1:* (FLAGS)");
    printf("Sending command: %s\n", command);
    send_command(sock, command);
    receive_response(sock, buffer, BUFFER_SIZE);

    // Log out
    strcpy(command, "A005 LOGOUT");
    printf("Sending command: %s\n", command);
    send_command(sock, command);
    receive_response(sock, buffer, BUFFER_SIZE);

    close(sock);
    printf("Connection closed. Goodbye!\n");
    
    return 0;
}