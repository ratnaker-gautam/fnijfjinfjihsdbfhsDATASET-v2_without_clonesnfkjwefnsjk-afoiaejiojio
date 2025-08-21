//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[BUFFER_SIZE];
    char *message;
    int num_clients = 0;

    // Create the server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Greet the new client
        message = "Welcome, new client!";
        send(client_sock, message, strlen(message), 0);

        // loop until the client disconnects
        while (1) {
            // Receive a message from the client
            if ((recv(client_sock, buffer, BUFFER_SIZE, 0)) <= 0) {
                perror("recv failed");
                break;
            }

            // Print the message
            printf("%s", buffer);

            // Send a response back to the client
            message = "You said: ";
            send(client_sock, message, strlen(message), 0);

            // Check if the client has disconnected
            if (recv(client_sock, buffer, BUFFER_SIZE, 0) <= 0) {
                break;
            }
        }

        // Close the client socket
        close(client_sock);

        // Increment the number of clients
        num_clients++;

        // Print the number of clients
        printf("Num clients: %d\n", num_clients);
    }

    // Close the server socket
    close(sock);

    return 0;
}