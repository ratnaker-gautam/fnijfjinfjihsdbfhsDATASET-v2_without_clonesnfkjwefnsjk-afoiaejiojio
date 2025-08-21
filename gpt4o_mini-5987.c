//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function prototypes
void handle_client(int client_socket);
void parse_command(char *buffer);
void block_ip(const char *ip_address);
void unblock_ip(const char *ip_address);
void show_blocks();

// A simple structure to store blocked IP addresses
typedef struct BlockedIP {
    char ip[INET_ADDRSTRLEN];
    struct BlockedIP *next;
} BlockedIP;

BlockedIP *blocked_ips = NULL;

// Main function: the fiery entry point for our Firewall
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t addr_len = sizeof(client_address);

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for connections, like a vigilant hawk
    if (listen(server_socket, 3) < 0) {
        perror("Error listening");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is active! Listening on port %d\n", PORT);

    while (1) {
        // Accept a connection from a client
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addr_len)) < 0) {
            perror("Error accepting connection");
            continue; // Move onto the next connection attempt
        }

        printf("Connection established with client: %s\n", inet_ntoa(client_address.sin_addr));
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}

// The mighty function that commands the firewall action!
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_read;

    // Read data from the client
    if ((bytes_read = read(client_socket, buffer, BUFFER_SIZE)) <= 0) {
        perror("Error reading from client");
        close(client_socket);
        return;
    }

    printf("Received command: %s\n", buffer);
    parse_command(buffer);

    // Close the connection
    close(client_socket);
}

// Parse the command and take action
void parse_command(char *buffer) {
    char command[10], ip_address[INET_ADDRSTRLEN];

    // Simple command parser
    if (sscanf(buffer, "%s %s", command, ip_address) != 2) {
        printf("Invalid command format. Use: BLOCK <ip> or UNBLOCK <ip>\n");
        return;
    }

    if (strcmp(command, "BLOCK") == 0) {
        block_ip(ip_address);
    } else if (strcmp(command, "UNBLOCK") == 0) {
        unblock_ip(ip_address);
    } else if (strcmp(command, "SHOW") == 0) {
        show_blocks();
    } else {
        printf("Unknown command: %s. Valid commands are BLOCK, UNBLOCK, SHOW.\n", command);
    }
}

// Block an IP address with flamboyance
void block_ip(const char *ip_address) {
    BlockedIP *new_block = (BlockedIP *)malloc(sizeof(BlockedIP));
    strcpy(new_block->ip, ip_address);
    new_block->next = blocked_ips;
    blocked_ips = new_block;
    printf("IP %s has been BLOCKED!\n", ip_address);
}

// Unblock an IP address with gusto
void unblock_ip(const char *ip_address) {
    BlockedIP *current = blocked_ips, *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->ip, ip_address) == 0) {
            if (prev == NULL) {
                // We're at the head
                blocked_ips = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            printf("IP %s has been UNBLOCKED!\n", ip_address);
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("IP %s is not in the block list!\n", ip_address);
}

// Display currently blocked IPs like trophies on a wall
void show_blocks() {
    BlockedIP *current = blocked_ips;
    if (current == NULL) {
        printf("No IPs are currently blocked.\n");
        return;
    }
    printf("Blocked IPs:\n");
    while (current != NULL) {
        printf("- %s\n", current->ip);
        current = current->next;
    }
}