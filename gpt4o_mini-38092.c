//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void pop3_send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);
}

void pop3_login(int sock, const char *user, const char *pass) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s\r\n", user);
    pop3_send_command(sock, command);
    
    snprintf(command, sizeof(command), "PASS %s\r\n", pass);
    pop3_send_command(sock, command);
}

void pop3_list(int sock) {
    pop3_send_command(sock, "LIST\r\n");
}

void pop3_retrieve(int sock, int msg_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %d\r\n", msg_number);
    pop3_send_command(sock, command);
}

void pop3_quit(int sock) {
    pop3_send_command(sock, "QUIT\r\n");
}

int main() {
    int sock;
    struct sockaddr_in server;
    const char *user = "your_username"; // Update with your email username
    const char *pass = "your_password"; // Update with your email password

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error("Could not create socket");
    }
    
    // Setup server information
    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Use your POP3 server IP here

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Connection failed");
    }

    // Initial server response
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Log in
    pop3_login(sock, user, pass);

    // List emails
    printf("\nListing messages:\n");
    pop3_list(sock);

    // Retrieve the first email (for demonstration)
    printf("\nRetrieving the first message:\n");
    pop3_retrieve(sock, 1);

    // Quit
    printf("\nExiting POP3 session...\n");
    pop3_quit(sock);
    
    // Close the socket
    close(sock);
    return 0;
}