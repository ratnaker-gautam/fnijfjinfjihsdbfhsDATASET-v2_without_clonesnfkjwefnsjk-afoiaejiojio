//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

volatile sig_atomic_t stop;

void handle_sigint(int sig) {
    stop = 1;
}

void firewall_rules(char *ip_address) {
    // Here we would implement rules, for simplicity let's say we block a specific IP
    if (strcmp(ip_address, "192.168.1.10") == 0) {
        printf("Access Denied: %s is blocked by firewall rules.\n", ip_address);
        exit(EXIT_FAILURE);
    }
    printf("Access Granted: %s is allowed.\n", ip_address);
}

void *connection_handler(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char client_ip[INET_ADDRSTRLEN];
    struct sockaddr_in peer;
    socklen_t peer_len = sizeof(peer);
    if (getpeername(sock, (struct sockaddr *)&peer, &peer_len) == -1) {
        perror("Error getting peer name");
        close(sock);
        pthread_exit(NULL);
    }

    inet_ntop(AF_INET, &peer.sin_addr, client_ip, sizeof(client_ip));
    printf("Connection from %s\n", client_ip);
    
    firewall_rules(client_ip);

    char buffer[BUFFER_SIZE];
    int read_size;
    
    while ((read_size = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate buffer
        printf("Received: %s\n", buffer);
        
        // Echo back the received message
        send(sock, buffer, read_size, 0);
    }
    
    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size == -1) {
        perror("recv failed");
    }
    
    close(sock);
    pthread_exit(NULL);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    signal(SIGINT, handle_sigint);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Firewall Server running on port %d\n", PORT);

    while (!stop) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            if (stop) break; // Break on SIGINT
            perror("Accept failed");
            continue;
        }
        
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, connection_handler, (void *)&new_socket) != 0) {
            perror("Could not create thread");
            return 1;
        }
    }

    close(server_fd);
    printf("Server shutting down gracefully...\n");
    return 0;
}