//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "imap.mailserver.com" // Substitute with your IMAP server
#define PORT 993
#define MAX_LINE 1024

static int socket_fd;

void error_handling(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_server() {
    struct sockaddr_in server_addr;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) error_handling("Socket creation failed!");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);
  
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection to server failed!");
    }
    printf("Connected to the IMAP server happily!\n");
}

void send_command(const char *command) {
    printf("Sending: %s", command); // Show what is being sent
    send(socket_fd, command, strlen(command), 0);
}

void receive_response() {
    char buffer[MAX_LINE];
    while (true) {
        ssize_t bytes_received = recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) break;

        buffer[bytes_received] = '\0'; // Null terminate the string
        printf("Received: %s", buffer);
        if (strstr(buffer, "OK") != NULL) break; // Break on OK response
    }
}

void login() {
    send_command("A001 LOGIN your_email@example.com your_password\r\n"); // Put your email and password!
    receive_response();
    printf("Logged in happily!\n");
}

void list_mailboxes() {
    send_command("A002 LIST \"\" \"*\"\r\n");
    receive_response();
}

void fetch_subjects() {
    send_command("A003 SELECT INBOX\r\n");
    receive_response();

    send_command("A004 SEARCH ALL\r\n");
    receive_response();

    // Fetch specific emails
    send_command("A005 FETCH 1:* (ENVELOPE)\r\n");
    receive_response();
}

void cleanup() {
    close(socket_fd);
    printf("Goodbye from the awesome IMAP client!\n");
}

int main() {
    printf("✨ Welcome to the Happy IMAP Client! ✨\n");

    connect_to_server();
    login();
    list_mailboxes();
    fetch_subjects();
    
    cleanup();
    return 0;
}