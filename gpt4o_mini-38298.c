//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void handle_client(int client_socket);
void sigchld_handler(int s);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Creating socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Binding the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for clients
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Handling SIGCHLD to prevent zombies
    signal(SIGCHLD, sigchld_handler);

    printf("Chat server started on port %d\n", PORT);
    
    while (1) {
        client_len = sizeof(client_addr);
        // Accepting a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("Accept failed");
            continue; // We can continue if accept fails
        }

        // Forking a new process for the client
        if (fork() == 0) {
            close(server_socket); // Child doesn't need the listener
            handle_client(client_socket);
            close(client_socket);
            exit(0); // Child process exits
        }
        close(client_socket); // Parent doesn't need the client socket
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    char name[30];

    // Greet the new client
    send(client_socket, "Welcome to the chat server! Please enter your name: ", 54, 0);
    bytes_read = recv(client_socket, name, sizeof(name) - 1, 0);
    if (bytes_read > 0) {
        name[bytes_read] = '\0'; // Null-terminate the string
        printf("%s has joined the chat.\n", name);
        char welcome_msg[80];
        snprintf(welcome_msg, sizeof(welcome_msg), "Hello, %s! You can start chatting. Type 'exit' to leave.\n", name);
        send(client_socket, welcome_msg, strlen(welcome_msg), 0);
    }

    while (1) {
        // Receiving messages from client
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) {
            break; // Exit loop on disconnect
        }

        buffer[bytes_read] = '\0'; // Null-terminate the received message
        printf("%s: %s", name, buffer);
        
        // Echoing back to the client
        if (strcmp(buffer, "exit\n") == 0) {
            send(client_socket, "Goodbye!\n", 9, 0);
            printf("%s has left the chat.\n", name);
            break;
        } else {
            char echo_msg[BUFFER_SIZE + 30];
            snprintf(echo_msg, sizeof(echo_msg), "You said: %s", buffer);
            send(client_socket, echo_msg, strlen(echo_msg), 0);
        }
    }
}

void sigchld_handler(int s) {
    // Wait for all dead processes to prevent zombies
    while (waitpid(-1, NULL, WNOHANG) > 0);
}