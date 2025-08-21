//GEMINI-pro DATASET v1.0 Category: Networking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of clients that can be connected to the server at any time.
#define MAX_CLIENTS 10

// Define the port number that the server will listen on.
#define PORT 8080

// Define the maximum size of the buffer that will be used to receive data from clients.
#define BUFFER_SIZE 1024

// Define the maximum number of bytes that can be sent to a client at any time.
#define SEND_BUFFER_SIZE 1024

// This function is used to handle incoming connections from clients.
void handle_client(int client_socket) {
    // Create a buffer to store the data that is received from the client.
    char buffer[BUFFER_SIZE];

    // Receive data from the client.
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

    // Check if there was an error receiving the data.
    if (bytes_received < 0) {
        perror("recv");
        close(client_socket);
        return;
    }

    // If the client sent a message, print it to the console.
    if (bytes_received > 0) {
        printf("Received message from client: %s", buffer);
    }

    // Send a message back to the client.
    char send_buffer[SEND_BUFFER_SIZE];
    strcpy(send_buffer, "Hello from the server!");
    int bytes_sent = send(client_socket, send_buffer, strlen(send_buffer), 0);

    // Check if there was an error sending the data.
    if (bytes_sent < 0) {
        perror("send");
        close(client_socket);
        return;
    }

    // Close the client socket.
    close(client_socket);
}

// This function is used to start the server.
void start_server() {
    // Create a socket for the server.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Check if there was an error creating the socket.
    if (server_socket < 0) {
        perror("socket");
        exit(1);
    }

    // Set the socket options.
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Bind the socket to the port.
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    int bind_result = bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address));

    // Check if there was an error binding the socket to the port.
    if (bind_result < 0) {
        perror("bind");
        close(server_socket);
        exit(1);
    }

    // Listen for incoming connections.
    int listen_result = listen(server_socket, MAX_CLIENTS);

    // Check if there was an error listening for incoming connections.
    if (listen_result < 0) {
        perror("listen");
        close(server_socket);
        exit(1);
    }

    // Accept incoming connections.
    while (1) {
        // Accept an incoming connection.
        int client_socket = accept(server_socket, NULL, NULL);

        // Check if there was an error accepting the incoming connection.
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Handle the incoming connection.
        handle_client(client_socket);
    }

    // Close the server socket.
    close(server_socket);
}

// This function is used to start the client.
void start_client(char *ip_address) {
    // Create a socket for the client.
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Check if there was an error creating the socket.
    if (client_socket < 0) {
        perror("socket");
        exit(1);
    }

    // Set the socket options.
    int opt = 1;
    setsockopt(client_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Connect to the server.
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr(ip_address);
    server_address.sin_port = htons(PORT);
    int connect_result = connect(client_socket, (struct sockaddr *) &server_address, sizeof(server_address));

    // Check if there was an error connecting to the server.
    if (connect_result < 0) {
        perror("connect");
        close(client_socket);
        exit(1);
    }

    // Send a message to the server.
    char message[SEND_BUFFER_SIZE];
    strcpy(message, "Hello from the client!");
    int bytes_sent = send(client_socket, message, strlen(message), 0);

    // Check if there was an error sending the message.
    if (bytes_sent < 0) {
        perror("send");
        close(client_socket);
        exit(1);
    }

    // Receive a message from the server.
    char buffer[BUFFER_SIZE];
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

    // Check if there was an error receiving the message.
    if (bytes_received < 0) {
        perror("recv");
        close(client_socket);
        exit(1);
    }

    // If the server sent a message, print it to the console.
    if (bytes_received > 0) {
        printf("Received message from server: %s", buffer);
    }

    // Close the client socket.
    close(client_socket);
}

// This is the main function.
int main(int argc, char *argv[]) {
    // Check if the user specified the IP address of the server.
    if (argc != 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        exit(1);
    }

    // Start the server.
    start_server();

    // Start the client.
    start_client(argv[1]);

    return 0;
}