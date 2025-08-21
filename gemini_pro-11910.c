//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum size of the message that can be sent or received
#define MAX_MESSAGE_SIZE 1024

// Define the structure of the message that will be sent or received
typedef struct message {
    char data[MAX_MESSAGE_SIZE];
    int size;
} message;

// Function to send a message to the client
void send_message(int socket, message *msg) {
    // Send the size of the message
    send(socket, &msg->size, sizeof(int), 0);

    // Send the data of the message
    send(socket, msg->data, msg->size, 0);
}

// Function to receive a message from the client
void receive_message(int socket, message *msg) {
    // Receive the size of the message
    recv(socket, &msg->size, sizeof(int), 0);

    // Receive the data of the message
    recv(socket, msg->data, msg->size, 0);
}

// Function to handle the client connection
void *handle_client(void *arg) {
    // Get the socket descriptor for the client
    int socket = (int) arg;

    // Create a buffer for the message
    message msg;

    // Receive the message from the client
    receive_message(socket, &msg);

    // Print the message from the client
    printf("Message from client: %s\n", msg.data);

    // Send a message back to the client
    strcpy(msg.data, "Hello from the server!");
    msg.size = strlen(msg.data) + 1;
    send_message(socket, &msg);

    // Close the socket
    close(socket);

    return NULL;
}

// Function to start the server
void start_server() {
    // Create a socket for the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create server socket");
        exit(1);
    }

    // Set the socket options
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Bind the socket to the port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Could not bind server socket to port");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Could not listen for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        // Accept the incoming connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Could not accept incoming connection");
            exit(1);
        }

        // Create a new thread to handle the client connection
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *) client_socket) < 0) {
            perror("Could not create thread to handle client connection");
            exit(1);
        }
    }

    // Close the server socket
    close(server_socket);
}

// Main function
int main() {
    // Start the server
    start_server();

    return 0;
}