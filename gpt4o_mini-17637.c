//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

// Function to display a message received from the server
void display_server_message(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("%s\n", buffer);
}

// Function to send a command to the POP3 server and display the response
void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    display_server_message(sock);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char username[50], password[50];
    
    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return EXIT_FAILURE;
    }

    // Define server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your server IP

    // Connect to the POP3 server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        return EXIT_FAILURE;
    }

    // Display welcome message from server
    display_server_message(sock);

    // User Login
    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0; // Remove trailing newline

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline

    // Send user command
    char user_command[100];
    snprintf(user_command, sizeof(user_command), "USER %s\r\n", username);
    send_command(sock, user_command);

    // Send pass command
    char pass_command[100];
    snprintf(pass_command, sizeof(pass_command), "PASS %s\r\n", password);
    send_command(sock, pass_command);

    // List emails in the mailbox
    send_command(sock, "LIST\r\n");

    // Retrieve a specific email (e.g., the first email)
    send_command(sock, "RETR 1\r\n");

    // Quit command
    send_command(sock, "QUIT\r\n");

    // Close the socket
    close(sock);
    return EXIT_SUCCESS;
}