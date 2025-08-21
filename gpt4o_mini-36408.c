//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void setup_firewall() {
    // Set up iptables to block unwanted traffic
    printf("Setting up firewall rules...\n");

    // Example command to block all incoming traffic except for SSH (port 22) and HTTP (port 80)
    system("iptables -P INPUT DROP");
    system("iptables -P FORWARD DROP");
    system("iptables -P OUTPUT ACCEPT");
    system("iptables -A INPUT -i lo -j ACCEPT");
    system("iptables -A INPUT -p tcp --dport 22 -j ACCEPT");
    system("iptables -A INPUT -p tcp --dport 80 -j ACCEPT");

    printf("Firewall rules set up successfully!\n");
}

void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_exit("Socket failed");
    }
    
    // Setting socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_exit("Set socket options failed");
    }
    
    // Define TCP socket address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_exit("Bind failed");
    }

    // Listening for connections
    if (listen(server_fd, 3) < 0) {
        error_exit("Listen failed");
    }

    printf("Server is listening on port %d...\n", PORT); 

    // Accepting connections
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
        printf("New connection accepted!\n");

        // Reading data from socket
        int bytes_read = read(new_socket, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            error_exit("Read failed");
        }
        
        printf("Received message: %s\n", buffer);

        // Responding to the client
        const char *welcome_msg = "Hello from the Firewall C Server!";
        send(new_socket, welcome_msg, strlen(welcome_msg), 0);
        printf("Response sent to the client!\n");

        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer for the next message
        close(new_socket);
    }

    if (new_socket < 0) {
        error_exit("Accept failed");
    }
}

int main() {
    // Surprise! The firewall is coming to life!
    printf("Initializing Firewall...\n");
    setup_firewall();
    
    // Will this work? Only one way to find out!
    printf("Starting the server...\n");
    start_server();

    return 0;
}