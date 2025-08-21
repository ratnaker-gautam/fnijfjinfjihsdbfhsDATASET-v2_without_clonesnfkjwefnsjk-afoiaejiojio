//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <signal.h>

#define SERVER_PORT 80
#define BUFFER_SIZE 1024

int server_socket;
int client_socket;

void terminate_server(int signum) {
    printf("Terminating server...\n");
    close(server_socket);
    close(client_socket);
    exit(0);
}

int main() {
    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        exit(1);
    }

    // Bind the server socket to the specified port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(SERVER_PORT);
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Error binding server socket");
        close(server_socket);
        exit(1);
    }

    // Listen for connections on the server socket
    if (listen(server_socket, 5) == -1) {
        perror("Error listening on server socket");
        close(server_socket);
        exit(1);
    }

    // Register a signal handler to terminate the server when the user presses Ctrl+C
    signal(SIGINT, terminate_server);

    // Loop forever, accepting connections and spawning child processes to handle them
    while (1) {
        // Accept a connection from a client
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_len);
        if (client_socket == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Fork a child process to handle the connection
        pid_t child_pid = fork();
        if (child_pid == -1) {
            perror("Error forking child process");
            close(client_socket);
            continue;
        } else if (child_pid == 0) {
            // Child process
            close(server_socket);

            // Receive the data from the client
            char buffer[BUFFER_SIZE];
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received == -1) {
                perror("Error receiving data from client");
                close(client_socket);
                exit(1);
            }

            // Calculate the speed
            double speed = (double) bytes_received / 1024 / 1024;

            // Send the speed back to the client
            char speed_string[BUFFER_SIZE];
            sprintf(speed_string, "%f", speed);
            int bytes_sent = send(client_socket, speed_string, strlen(speed_string), 0);
            if (bytes_sent == -1) {
                perror("Error sending data to client");
                close(client_socket);
                exit(1);
            }

            close(client_socket);
            exit(0);
        } else {
            // Parent process
            close(client_socket);
        }
    }

    return 0;
}