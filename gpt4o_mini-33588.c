//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SERVER "YOUR_POP3_SERVER"
#define USERNAME "YOUR_USERNAME"
#define PASSWORD "YOUR_PASSWORD"
#define PORT 110

void connect_to_server(int *sock, struct sockaddr_in *server_addr) {
    *sock = socket(AF_INET, SOCK_STREAM, 0);
    if (*sock < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr->sin_addr);

    if (connect(*sock, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        perror("Error connecting to server");
        close(*sock);
        exit(EXIT_FAILURE);
    }
}

void send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
}

void receive_response(int sock) {
    char response[BUFFER_SIZE];
    memset(response, 0, sizeof(response));
    recv(sock, response, sizeof(response) - 1, 0);
    printf("%s", response);
}

void authenticate(int sock) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s\r\n", USERNAME);
    send_command(sock, command);
    receive_response(sock);

    snprintf(command, sizeof(command), "PASS %s\r\n", PASSWORD);
    send_command(sock, command);
    receive_response(sock);
}

void list_messages(int sock) {
    send_command(sock, "LIST\r\n");
    receive_response(sock);
}

void retrieve_message(int sock, int msg_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %d\r\n", msg_number);
    send_command(sock, command);
    receive_response(sock);
}

void quit_connection(int sock) {
    send_command(sock, "QUIT\r\n");
    receive_response(sock);
    close(sock);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;

    connect_to_server(&sock, &server_addr);
    
    // Receive greeting message
    receive_response(sock);
    
    // Authenticate the user
    authenticate(sock);
    
    // List the messages
    printf("\nAvailable Messages:\n");
    list_messages(sock);
    
    // Retrieve the first message for example
    printf("\nRetrieving Message 1:\n");
    retrieve_message(sock, 1);
    
    // Clean up and quit
    quit_connection(sock);

    return 0;
}