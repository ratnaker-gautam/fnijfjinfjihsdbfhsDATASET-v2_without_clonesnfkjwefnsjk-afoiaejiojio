//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110 // Default POP3 port
#define BUFFER_SIZE 1024
#define MAX_EMAILS 100

typedef struct {
    char subject[100];
    char from[100];
    char date[100];
    char body[BUFFER_SIZE];
} Email;

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_pop3_server(int *socket_fd, const char *hostname, int port) {
    struct sockaddr_in server_address;

    *socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (*socket_fd < 0) {
        error("Failed to open socket");
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server_address.sin_addr);

    if (connect(*socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        error("Connection to the server failed");
    }

    // Receive server greeting
    char buffer[BUFFER_SIZE];
    recv(*socket_fd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);
}

void send_command(int socket_fd, const char *command) {
    send(socket_fd, command, strlen(command), 0);
}

void receive_response(int socket_fd, char *response) {
    recv(socket_fd, response, BUFFER_SIZE, 0);
    printf("Response: %s", response);
}

void login(int socket_fd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(socket_fd, command);
    
    char response[BUFFER_SIZE];
    receive_response(socket_fd, response);

    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(socket_fd, command);
    receive_response(socket_fd, response);
}

void fetch_email_list(int socket_fd) {
    send_command(socket_fd, "LIST\r\n");
    char response[BUFFER_SIZE];
    receive_response(socket_fd, response);
}

void fetch_email(int socket_fd, int email_index) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %d\r\n", email_index);
    send_command(socket_fd, command);
    
    char response[BUFFER_SIZE];
    receive_response(socket_fd, response);
}

void quit_pop3(int socket_fd) {
    send_command(socket_fd, "QUIT\r\n");
    char response[BUFFER_SIZE];
    receive_response(socket_fd, response);
    close(socket_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int socket_fd;
    connect_to_pop3_server(&socket_fd, hostname, PORT);

    login(socket_fd, username, password);
    fetch_email_list(socket_fd);
    
    // Fetching a few emails (max 5 for demonstration)
    for (int i = 1; i <= 5; i++) {
        printf("Fetching email #%d\n", i);
        fetch_email(socket_fd, i);
    }

    quit_pop3(socket_fd);
    return 0;
}