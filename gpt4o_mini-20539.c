//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handler(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void block_ip(const char* ip) {
    char command[256];
    snprintf(command, sizeof(command), "sudo iptables -A INPUT -s %s -j DROP", ip);
    system(command);
    printf("Blocked IP: %s\n", ip);
}

void unblock_ip(const char* ip) {
    char command[256];
    snprintf(command, sizeof(command), "sudo iptables -D INPUT -s %s -j DROP", ip);
    system(command);
    printf("Unblocked IP: %s\n", ip);
}

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    bzero(buffer, BUFFER_SIZE);
    
    // Receive client's message
    int n = read(client_socket, buffer, sizeof(buffer)-1);
    if (n < 0) {
        error_handler("Error reading from socket");
    }
    
    printf("Received: %s\n", buffer);
    
    // Interpret the message and take action
    if (strncmp(buffer, "BLOCK", 5) == 0) {
        char ip[16];
        sscanf(buffer + 6, "%15s", ip);
        block_ip(ip);
        write(client_socket, "Blocked", strlen("Blocked"));
    } else if (strncmp(buffer, "UNBLOCK", 7) == 0) {
        char ip[16];
        sscanf(buffer + 8, "%15s", ip);
        unblock_ip(ip);
        write(client_socket, "Unblocked", strlen("Unblocked"));
    } else {
        write(client_socket, "Unknown Command", strlen("Unknown Command"));
    }
    
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error_handler("Cannot create socket");
    }

    // Prepare the sockaddr_in structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handler("Bind failed");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        error_handler("Listening failed");
    }

    printf("Firewall service running on port %d...\n", PORT);
    
    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            error_handler("Accept failed");
        }
        
        // Debugging output for incoming connection
        printf("Accepted a connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        
        // Handle the request
        handle_request(client_socket);
    }
    
    // Closing the server socket (Unreachable code, but good practice)
    close(server_socket);
    return 0;
}