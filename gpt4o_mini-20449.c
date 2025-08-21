//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

// The Ether Shroud - a firewall program in the post-apocalyptic wasteland
struct EtherShroud {
    int server_fd;
    struct sockaddr_in address;
    int opt;
    int addrlen;
    char incoming_buffer[BUFFER_SIZE];
};

// Function to create a socket and bind it
int initialize_firewall(struct EtherShroud *shroud) {
    // Creating socket file descriptor
    if ((shroud->server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Ether Shroud: Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options for reuse
    shroud->opt = 1;
    setsockopt(shroud->server_fd, SOL_SOCKET, SO_REUSEADDR, &shroud->opt, sizeof(shroud->opt));

    // Initialize structure
    shroud->address.sin_family = AF_INET;
    shroud->address.sin_addr.s_addr = INADDR_ANY;
    shroud->address.sin_port = htons(PORT);
    shroud->addrlen = sizeof(shroud->address);

    // Binding the socket
    if (bind(shroud->server_fd, (struct sockaddr *)&shroud->address, 
             sizeof(shroud->address)) < 0) {
        perror("Ether Shroud: Bind failed");
        close(shroud->server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(shroud->server_fd, MAX_CLIENTS) < 0) {
        perror("Ether Shroud: Listen failed");
        close(shroud->server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Ether Shroud: Listening on port %d...\n", PORT);
    return 0;
}

// Clean the buffer from "zombies" - unwanted traffic
void clean_buffer(char *buffer) {
    if (buffer) {
        memset(buffer, 0, BUFFER_SIZE);
    }
}

// Function to accept and filter incoming connections
void accept_and_filter(struct EtherShroud *shroud) {
    int client_fd;
    char ip_address[INET_ADDRSTRLEN];
    long valread;

    while (1) {
        printf("Ether Shroud: Awaiting connection...\n");
        if ((client_fd = accept(shroud->server_fd, 
                                  (struct sockaddr *)&shroud->address, 
                                  (socklen_t*)&shroud->addrlen)) < 0) {
            perror("Ether Shroud: Accept failed");
            continue;
        }

        // Convert IP address to string
        inet_ntop(AF_INET, &shroud->address.sin_addr, ip_address, sizeof(ip_address));
        printf("Ether Shroud: Connection accepted from %s\n", ip_address);

        // Read data from client
        clean_buffer(shroud->incoming_buffer);
        valread = read(client_fd, shroud->incoming_buffer, BUFFER_SIZE);
        printf("Ether Shroud: Received data: %s\n", shroud->incoming_buffer);

        // Filter incoming data for valid traffic
        if (strstr(shroud->incoming_buffer, "VALID_TRAFFIC")) {
            printf("Ether Shroud: Traffic accepted from %s\n", ip_address);
            send(client_fd, "ACK: Traffic Accepted\n", 22, 0);
        } else {
            printf("Ether Shroud: Traffic blocked from %s\n", ip_address);
            send(client_fd, "DENIED: Invalid Traffic\n", 24, 0);
        }
        close(client_fd);
    }
}

int main() {
    struct EtherShroud shroud;
    initialize_firewall(&shroud);
    accept_and_filter(&shroud);
    close(shroud.server_fd);
    return 0;
}