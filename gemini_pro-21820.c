//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

// Maximum size of the input buffer
#define MAX_INPUT_BUFFER_SIZE 256

// Function to check if a string matches a specific pattern
int string_matches_pattern(const char *string, const char *pattern) {
    // Iterate over the characters in the string and pattern
    while (*string != '\0' && *pattern != '\0') {
        // Check if the current characters match
        if (*string != *pattern) {
            // Characters do not match, return false
            return 0;
        }

        // Advance to the next characters
        string++;
        pattern++;
    }

    // Reached the end of both the string and pattern, return true
    return 1;
}

// Function to validate the input
int validate_input(char *input, int *port) {
    // Check if the input is not empty
    if (strlen(input) == 0) {
        printf("Error: Input cannot be empty.\n");
        return 0;
    }

    // Check if the input contains only digits
    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            printf("Error: Input must contain only digits.\n");
            return 0;
        }
    }

    // Convert the input to an integer
    *port = atoi(input);

    // Check if the input is in the valid range for ports
    if (*port < 1 || *port > 65535) {
        printf("Error: Port number must be between 1 and 65535.\n");
        return 0;
    }

    // The input is valid, return true
    return 1;
}

// Function to create a socket
int create_socket(int port) {
    // Create a socket file descriptor
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (socket_fd == -1) {
        perror("Error: Failed to create socket.");
        return -1;
    }

    // Create the socket address
    struct sockaddr_in socket_address;
    memset(&socket_address, 0, sizeof(socket_address));
    socket_address.sin_family = AF_INET;
    socket_address.sin_addr.s_addr = htonl(INADDR_ANY);
    socket_address.sin_port = htons(port);

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr *) &socket_address, sizeof(socket_address)) == -1) {
        perror("Error: Failed to bind socket.");
        close(socket_fd);
        return -1;
    }

    // Listen for incoming connections
    if (listen(socket_fd, 10) == -1) {
        perror("Error: Failed to listen on socket.");
        close(socket_fd);
        return -1;
    }

    // Return the socket file descriptor
    return socket_fd;
}

// Function to accept an incoming connection
int accept_connection(int socket_fd) {
    // Accept an incoming connection
    int client_socket_fd = accept(socket_fd, NULL, NULL);

    // Check if the connection was accepted successfully
    if (client_socket_fd == -1) {
        perror("Error: Failed to accept connection.");
        return -1;
    }

    // Return the client socket file descriptor
    return client_socket_fd;
}

// Function to receive data from a client
int receive_data(int client_socket_fd, char *buffer) {
    // Receive data from the client
    int bytes_received = recv(client_socket_fd, buffer, MAX_INPUT_BUFFER_SIZE, 0);

    // Check if data was received successfully
    if (bytes_received == -1) {
        perror("Error: Failed to receive data.");
        return -1;
    }

    // Return the number of bytes received
    return bytes_received;
}

// Function to send data to a client
int send_data(int client_socket_fd, char *buffer) {
    // Send data to the client
    int bytes_sent = send(client_socket_fd, buffer, strlen(buffer), 0);

    // Check if data was sent successfully
    if (bytes_sent == -1) {
        perror("Error: Failed to send data.");
        return -1;
    }

    // Return the number of bytes sent
    return bytes_sent;
}

// Function to close a socket
int close_socket(int socket_fd) {
    // Close the socket
    if (close(socket_fd) == -1) {
        perror("Error: Failed to close socket.");
        return -1;
    }

    // Return 0 to indicate success
    return 0;
}

// Main function
int main() {
    // Welcome the user
    printf("Welcome to the Immersive C Firewall!\n");
    
    // Get the input
    char input[MAX_INPUT_BUFFER_SIZE];
    printf("Enter the port number to listen on (1-65535): ");
    fgets(input, MAX_INPUT_BUFFER_SIZE, stdin);

    // Validate the input
    int port;
    if (!validate_input(input, &port)) {
        printf("Invalid input. Exiting.\n");
        return 1;
    }

    // Create the socket
    int socket_fd = create_socket(port);
    if (socket_fd == -1) {
        printf("Failed to create socket. Exiting.\n");
        return 1;
    }

    // Accept an incoming connection
    int client_socket_fd = accept_connection(socket_fd);
    if (client_socket_fd == -1) {
        printf("Failed to accept connection. Exiting.\n");
        close_socket(socket_fd);
        return 1;
    }

    // Receive data from the client
    char buffer[MAX_INPUT_BUFFER_SIZE];
    int bytes_received = receive_data(client_socket_fd, buffer);
    if (bytes_received == -1) {
        printf("Failed to receive data. Exiting.\n");
        close_socket(client_socket_fd);
        close_socket(socket_fd);
        return 1;
    }

    // Check if the received data is a valid command
    int command_valid = 0;
    if (string_matches_pattern(buffer, "CONNECT")) {
        command_valid = 1;
    } else if (string_matches_pattern(buffer, "DISCONNECT")) {
        command_valid = 1;
    }

    // Respond to the client based on the command
    if (command_valid) {
        // Send a success message to the client
        send_data(client_socket_fd, "Command accepted.\n");
    } else {
        // Send an error message to the client
        send_data(client_socket_fd, "Invalid command.\n");
    }

    // Close the client socket
    close_socket(client_socket_fd);

    // Close the socket
    close_socket(socket_fd);

    // Thank the user
    printf("Thank you for using the Immersive C Firewall!\n");

    // Return 0 to indicate success
    return 0;
}