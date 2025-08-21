//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void recv_response(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    read(sock, buffer, sizeof(buffer)-1);
    printf("%s", buffer);
}

void send_command(int sock, const char *command) {
    write(sock, command, strlen(command));
    printf("Sent: %s", command);
    recv_response(sock);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char *server_ip = "your.pop3.server"; // Replace with your POP3 server IP
    char command[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) error("ERROR opening socket");

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if (inet_pton(AF_INET, server_ip, &server.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address/ Address not supported\n");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Connection failed");
    }

    recv_response(sock); // Receive welcome message

    // Authenticate (example username and password)
    printf("Enter username: ");
    char username[BUFFER_SIZE];
    fgets(username, sizeof(username), stdin);
    strtok(username, "\n"); // Remove newline character

    printf("Enter password: ");
    char password[BUFFER_SIZE];
    fgets(password, sizeof(password), stdin);
    strtok(password, "\n"); // Remove newline character

    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sock, command);
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sock, command);

    // List messages
    send_command(sock, "LIST\r\n");

    // Retrieve a specific message
    int message_number;
    printf("Enter message number to retrieve: ");
    scanf("%d", &message_number);
    snprintf(command, sizeof(command), "RETR %d\r\n", message_number);
    send_command(sock, command);

    // Delete a message
    printf("Do you want to delete the message? (y/n): ");
    char delete_choice;
    getchar(); // Clear newline from stdin
    scanf("%c", &delete_choice);
    if (delete_choice == 'y') {
        snprintf(command, sizeof(command), "DELE %d\r\n", message_number);
        send_command(sock, command);
    }

    // Quit session
    send_command(sock, "QUIT\r\n");

    // Close socket
    close(sock);
    return 0;
}