//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 4096

void handle_request(int new_socket);
void block_ip(const char *ip_address);
void allow_ip(const char *ip_address);
int is_blocked(const char *ip_address);

typedef struct {
    char blocked_ips[100][16];
    int count;
} Firewall;

Firewall firewall;

void initialize_firewall() {
    firewall.count = 0;
    printf("Firewall initialized. Ready to block malicious IPs...\n");
}

int main() {
    initialize_firewall();

    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            break;
        }

        char ip_address[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &address.sin_addr, ip_address, sizeof(ip_address));
        
        printf("Connection accepted from %s\n", ip_address);
        
        // Check if IP is blocked
        if (is_blocked(ip_address)) {
            printf("Blocked IP %s attempted to connect. Closing connection.\n", ip_address);
            close(new_socket);
            continue;
        }

        // Handle the request
        handle_request(new_socket);
        close(new_socket);
    }

    close(server_fd);
    return 0;
}

void handle_request(int new_socket) {
    char buffer[BUF_SIZE] = {0};
    read(new_socket, buffer, BUF_SIZE);
    
    // Here we just print the request for demonstration
    printf("Received request:\n%s\n", buffer);

    // Simple response
    const char *response = "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nHello from the Firewall!\n";
    send(new_socket, response, strlen(response), 0);
}

void block_ip(const char *ip_address) {
    if (firewall.count < 100) {
        strcpy(firewall.blocked_ips[firewall.count], ip_address);
        firewall.count++;
        printf("Blocked IP: %s\n", ip_address);
    } else {
        printf("IP Block list is full!\n");
    }
}

void allow_ip(const char *ip_address) {
    for (int i = 0; i < firewall.count; i++) {
        if (strcmp(firewall.blocked_ips[i], ip_address) == 0) {
            printf("Allowed IP: %s\n", ip_address);
            for (int j = i; j < firewall.count - 1; j++) {
                strcpy(firewall.blocked_ips[j], firewall.blocked_ips[j + 1]);
            }
            firewall.count--;
            return;
        }
    }
    printf("IP %s is not in the block list.\n", ip_address);
}

int is_blocked(const char *ip_address) {
    for (int i = 0; i < firewall.count; i++) {
        if (strcmp(firewall.blocked_ips[i], ip_address) == 0) {
            return 1; // IP is blocked
        }
    }
    return 0; // IP is not blocked
}