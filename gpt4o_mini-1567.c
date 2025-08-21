//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BLOCKED_IP "192.168.1.10"

int is_blocked(const char *client_ip) {
    return strcmp(client_ip, BLOCKED_IP) == 0;
}

void log_request(const char *client_ip) {
    FILE *log_file = fopen("firewall.log", "a");
    if (log_file == NULL) {
        perror("Unable to open log file");
        return;
    }
    fprintf(log_file, "Request from: %s\n", client_ip);
    fclose(log_file);
}

void handle_client(int new_socket, struct sockaddr_in client_addr) {
    char buffer[BUFFER_SIZE] = {0};
    char client_ip[INET_ADDRSTRLEN];

    // Convert the address to a string
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

    log_request(client_ip);
  
    // Check if the client IP is blocked
    if (is_blocked(client_ip)) {
        const char *message = "HTTP/1.1 403 Forbidden\r\nContent-Type: text/plain\r\n\r\nAccess Denied.\n";
        send(new_socket, message, strlen(message), 0);
        printf("Blocked request from: %s\n", client_ip);
    } else {
        const char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nWelcome to the server!\n";
        send(new_socket, message, strlen(message), 0);
        printf("Accepted request from: %s\n", client_ip);
    }

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;  // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept all incoming interfaces
    address.sin_port = htons(PORT); // Convert to network byte order

    // Bind the socket to the defined address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Firewall listening on port %d...\n", PORT);

    // Main loop to accept incoming connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        handle_client(new_socket, address);
    }

    close(server_fd);
    return 0;
}