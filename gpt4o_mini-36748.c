//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 110   // Default POP3 Port
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void pop3_send(int socket, const char* command) {
    send(socket, command, strlen(command), 0);
}

void pop3_receive(int socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

int main() {
    int socket_desc;
    struct sockaddr_in server;
    const char *server_ip = "127.0.0.1";
    const char *username = "your_email@example.com"; // Replace with your email
    const char *password = "your_password"; // Replace with your password

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        error("Could not create socket");
    }
    printf("Socket created!\n");

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if (inet_pton(AF_INET, server_ip, &server.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to the server
    if (connect(socket_desc, (struct sockaddr*)&server, sizeof(server)) < 0) {
        error("Connection Failed");
    }
    printf("Connected to POP3 server: %s\n", server_ip);

    // Receive server welcome message
    pop3_receive(socket_desc);

    // Authenticate with USER command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    pop3_send(socket_desc, command);
    pop3_receive(socket_desc);

    // Authenticate with PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    pop3_send(socket_desc, command);
    pop3_receive(socket_desc);

    // Display messages in the mailbox with LIST command
    snprintf(command, sizeof(command), "LIST\r\n");
    pop3_send(socket_desc, command);
    pop3_receive(socket_desc);

    // Fetching individual emails with RETR command
    snprintf(command, sizeof(command), "RETR 1\r\n");
    pop3_send(socket_desc, command);
    pop3_receive(socket_desc);

    // Marking email for deletion
    snprintf(command, sizeof(command), "DELE 1\r\n");
    pop3_send(socket_desc, command);
    pop3_receive(socket_desc);

    // Logout from the POP3 server
    snprintf(command, sizeof(command), "QUIT\r\n");
    pop3_send(socket_desc, command);
    pop3_receive(socket_desc);

    // Close the socket
    close(socket_desc);
    printf("Connection closed. See you next time!\n");

    return 0;
}