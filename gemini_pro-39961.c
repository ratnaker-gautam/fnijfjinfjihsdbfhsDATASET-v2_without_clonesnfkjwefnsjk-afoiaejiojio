//GEMINI-pro DATASET v1.0 Category: Networking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Prepare to build the server!
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed!");
        return -1;
    }

    // Set up the server's address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY); // Accept connections from any client
    server_address.sin_port = htons(8080); // Use port 8080

    // Bind the socket to the server's address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Socket bind failed!");
        close(server_socket);
        return -1;
    }

    // Ready to accept connections!
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed!");
        close(server_socket);
        return -1;
    }

    printf("Server is up and running! I'm so excited to chat with you :)\n");

    // Handle client connections in a loop
    while (1) {
        // Accept an incoming connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accept failed!");
            continue;
        }

        // Read the message from the client
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        int received_bytes = read(client_socket, buffer, sizeof(buffer));
        if (received_bytes < 0) {
            perror("Read failed!");
            close(client_socket);
            continue;
        }

        // Process the message from the client
        printf("Client message: %s\n", buffer);
        if (strcmp(buffer, "Hello") == 0) {
            // Send a response to the client
            const char *response = "Hello there! I'm so thrilled to meet you!";
            if (write(client_socket, response, strlen(response)) < 0) {
                perror("Write failed!");
                close(client_socket);
                continue;
            }
        } else if (strcmp(buffer, "Bye") == 0) {
            // Send a goodbye message and close the connection
            const char *response = "Goodbye! It was a pleasure chatting with you! :)";
            if (write(client_socket, response, strlen(response)) < 0) {
                perror("Write failed!");
                close(client_socket);
                continue;
            }
            close(client_socket);
        } else {
            // Send a generic response
            const char *response = "I'm sorry, I don't understand that command. Please try again!";
            if (write(client_socket, response, strlen(response)) < 0) {
                perror("Write failed!");
                close(client_socket);
                continue;
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}