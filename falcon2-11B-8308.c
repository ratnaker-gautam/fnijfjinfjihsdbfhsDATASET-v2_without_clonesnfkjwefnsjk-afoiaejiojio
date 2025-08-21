//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <signal.h>
#include <sys/wait.h>

// Define the server port
#define PORT 8080

// Define the request buffer size
#define BUFSIZE 1024

// Define the server IP address and port
char *server_ip = "127.0.0.1";
int server_port = PORT;

// Define the request buffer
char request_buffer[BUFSIZE];

// Define the response buffer
char response_buffer[BUFSIZE];

// Define the header format
char header_format[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";

// Define the content of the HTML response
char html_content[] = "<html><body><h1>Hello, World!</h1></body></html>";

// Function to handle incoming client requests
void handle_request(int client_socket) {
    // Read the request from the client
    int num_bytes_read = read(client_socket, request_buffer, BUFSIZE);
    if (num_bytes_read < 0) {
        perror("read");
        return;
    }

    // Print the request to the console
    printf("Request: %s\n", request_buffer);

    // Parse the request and construct the response
    char *request_method = strtok(request_buffer, " ");
    char *request_url = strtok(NULL, " ");

    // If the request is a GET request for the root URL
    if (strcmp(request_method, "GET") == 0 && strcmp(request_url, "/") == 0) {
        sprintf(response_buffer, header_format, html_content);
    }

    // Otherwise, construct a 404 error response
    else {
        sprintf(response_buffer, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>");
    }

    // Send the response back to the client
    send(client_socket, response_buffer, strlen(response_buffer), 0);

    // Close the client socket
    close(client_socket);
}

// Function to handle client disconnections
void handle_client_disconnect(int client_socket) {
    close(client_socket);
}

// Main function
int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Set up the server address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr(server_ip);
    server_address.sin_port = htons(server_port);

    // Bind the socket to the server address and port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming client connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Accept incoming client connections
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        perror("accept");
        return 1;
    }

    // Register a signal handler for SIGCHLD
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    // Fork a new process to handle the client connection
    pid_t child_pid = fork();
    if (child_pid == 0) {
        // Child process - handle the client connection
        handle_request(client_socket);
        exit(0);
    } else {
        // Parent process - wait for the child process to exit
        waitpid(child_pid, NULL, 0);
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}