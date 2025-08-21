//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define constants
#define POP3_PORT 110
#define BUFFER_SIZE 1024

// Function prototypes
void send_command(int socket, const char *command, char *response);
void fetch_messages(int socket);
void print_response(const char *response);

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <POP3 server> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *pop3_server = argv[1];
    const char *username = argv[2];
    char password[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Setup server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    server.sin_addr.s_addr = inet_addr(pop3_server);

    // Connect to POP3 server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection to server failed");
        close(sock);
        return EXIT_FAILURE;
    }
    
    // Receive server greeting
    recv(sock, response, sizeof(response) - 1, 0);
    print_response(response);
    
    // Prompt for password
    printf("Enter Password for %s: ", username);
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    // Login to POP3 server
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sock, command, response);
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sock, command, response);

    // Fetch messages
    fetch_messages(sock);
    
    // Quit session
    send_command(sock, "QUIT\r\n", response);

    // Cleanup
    close(sock);
    return EXIT_SUCCESS;
}

void send_command(int socket, const char *command, char *response) {
    send(socket, command, strlen(command), 0);
    recv(socket, response, BUFFER_SIZE - 1, 0);
    print_response(response);
}

void fetch_messages(int socket) {
    char response[BUFFER_SIZE];
    send_command(socket, "LIST\r\n", response); // Request message list

    // Now we will fetch each message
    char list_command[BUFFER_SIZE];
    char message_number[10];
    int msg_count = atoi(response + 4); // Assuming response width with status code

    for (int i = 1; i <= msg_count; i++) {
        snprintf(list_command, sizeof(list_command), "RETR %d\r\n", i);
        send_command(socket, list_command, response); // Retrieve message
    }
}

void print_response(const char *response) {
    printf("Server Response: %s", response);
    fflush(stdout);
}