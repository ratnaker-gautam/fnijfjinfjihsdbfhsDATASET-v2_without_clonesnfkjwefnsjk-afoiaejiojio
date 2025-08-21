//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

// Function prototypes
int connect_to_pop3_server(const char *server, int port);
void handle_response(int sock);
void user_authentication(int sock, const char *username, const char *password);
void list_messages(int sock);
void get_message(int sock, int msg_num);

// Function to connect to POP3 server
int connect_to_pop3_server(const char *server, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to handle response from server
void handle_response(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
    if (strncmp(buffer, "+OK", 3) != 0) {
        fprintf(stderr, "Error in response from server.\n");
        close(sock);
        exit(EXIT_FAILURE);
    }
}

// Function to authenticate user
void user_authentication(int sock, const char *username, const char *password) {
    char cmd[BUFFER_SIZE];
    
    snprintf(cmd, sizeof(cmd), "USER %s\r\n", username);
    send(sock, cmd, strlen(cmd), 0);
    handle_response(sock);

    snprintf(cmd, sizeof(cmd), "PASS %s\r\n", password);
    send(sock, cmd, strlen(cmd), 0);
    handle_response(sock);
}

// Function to list messages
void list_messages(int sock) {
    char cmd[] = "LIST\r\n";
    send(sock, cmd, strlen(cmd), 0);
    handle_response(sock);
}

// Function to get a specific message
void get_message(int sock, int msg_num) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "RETR %d\r\n", msg_num);
    send(sock, cmd, strlen(cmd), 0);
    
    handle_response(sock);
}

// Main function
int main() {
    const char *server = "pop.yourserver.com"; // Replace with your POP3 server
    const char *username = "yourusername";      // Replace with your username
    const char *password = "yourpassword";      // Replace with your password

    int sock = connect_to_pop3_server(server, PORT);
    handle_response(sock);

    user_authentication(sock, username, password);
    
    list_messages(sock);
    
    int msg_num;
    printf("Enter message number to retrieve (or 0 to quit): ");
    while (scanf("%d", &msg_num) && msg_num != 0) {
        get_message(sock, msg_num);
        printf("Enter message number to retrieve (or 0 to quit): ");
    }

    char cmd[] = "QUIT\r\n";
    send(sock, cmd, strlen(cmd), 0);
    handle_response(sock);
    
    close(sock);
    return 0;
}