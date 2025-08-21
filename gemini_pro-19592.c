//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024 // Maximum size of a message

// Introspective chat server
int main() {
    // Define the server's address
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(8080);

    // Create a socket for the server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to the server's address
    if (bind(server_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sock, 5) == -1) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Main loop: accept incoming connections and handle each client
    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Spawn a child process to handle the client
        pid_t pid = fork();
        if (pid == -1) {
            perror("Error spawning child process");
            continue;
        }

        // Child process: handle the client
        if (pid == 0) {
            // Close the server socket in the child process
            close(server_sock);

            // Buffer for receiving messages
            char buf[BUF_SIZE];

            // Main loop: receive messages from the client and echo them back
            while (1) {
                // Receive a message from the client
                int num_bytes_received = recv(client_sock, buf, BUF_SIZE, 0);
                if (num_bytes_received == -1) {
                    perror("Error receiving message from client");
                    break;
                } else if (num_bytes_received == 0) {
                    // Client has disconnected
                    printf("Client disconnected\n");
                    break;
                }

                // Echo the message back to the client
                if (send(client_sock, buf, num_bytes_received, 0) == -1) {
                    perror("Error sending message to client");
                    break;
                }
            }

            // Close the client socket
            close(client_sock);

            // Exit the child process
            exit(0);
        }

        // Parent process: continue listening for incoming connections
        close(client_sock);
    }

    // Close the server socket
    close(server_sock);

    return 0;
}