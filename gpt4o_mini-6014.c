//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    send(sock, "\r\n", 2, 0);
}

void receive_response(int sock, char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    char *pop3_server = "pop.your-email-provider.com"; // Change to your POP3 server
    const char *username = "your-email@example.com"; // Change to your email
    const char *password = "your-password"; // Change to your password
    
    // Step 1: Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Could not create socket");
        return 1;
    }
    
    // Step 2: Prepare the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(110); // POP3 port
    server.sin_addr.s_addr = inet_addr("YOUR_SERVER_IP"); // Change to the actual IP of the server

    // Step 3: Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        return 1;
    }

    // Step 4: Receive the server greeting
    receive_response(sock, buffer);

    // Step 5: Log in to the server
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sock, command);
    receive_response(sock, buffer);

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sock, command);
    receive_response(sock, buffer);

    // Step 6: List messages
    send_command(sock, "LIST");
    receive_response(sock, buffer);

    // Step 7: Fetch a specific email by index
    snprintf(command, sizeof(command), "RETR 1"); // Fetching the first email
    send_command(sock, command);
    receive_response(sock, buffer);

    // Step 8: Clean up and close the connection
    send_command(sock, "QUIT");
    receive_response(sock, buffer);

    close(sock);
    printf("Disconnected from server. Happy emailing!\n");

    return 0;
}