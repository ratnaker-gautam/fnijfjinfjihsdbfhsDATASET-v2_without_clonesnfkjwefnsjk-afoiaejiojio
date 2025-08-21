//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080
#define MAX_PENDING_CONN 5
#define BUFFER_SIZE 1024

// Function to create a socket and handle errors
int create_socket() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind the socket to a port
void bind_socket(int sock, struct sockaddr_in *server_addr) {
    if (bind(sock, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        perror("Bind failed");
        close(sock);
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void start_listening(int sock) {
    if (listen(sock, MAX_PENDING_CONN) < 0) {
        perror("Listening failed");
        close(sock);
        exit(EXIT_FAILURE);
    }
}

// Function to analyze packet information
void analyze_packet(char *buffer, size_t size) {
    struct iphdr *ip_header = (struct iphdr *)buffer;
    struct tcphdr *tcp_header;

    if (size < sizeof(struct iphdr)) {
        printf("Received Packet too small to analyze.\n");
        return;
    }

    tcp_header = (struct tcphdr *)(buffer + (ip_header->ihl * 4));
    
    printf("Received Packet:\n");
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)&ip_header->saddr));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&ip_header->daddr));
    printf("Source Port: %u\n", ntohs(tcp_header->source));
    printf("Destination Port: %u\n", ntohs(tcp_header->dest));
    
    // Check for suspicious flags (e.g., SYN floods)
    if (tcp_header->syn && !tcp_header->ack) {
        printf("Suspicious SYN Packet Detected!\n");
    }
}

// Function to handle incoming connections
void handle_connection(int client_sock) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    bytes_received = recv(client_sock, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("Receive failed");
        close(client_sock);
        return;
    }

    analyze_packet(buffer, bytes_received);
    
    const char *response = "HTTP/1.1 200 OK\nContent-Length: 0\n\n";
    send(client_sock, response, strlen(response), 0);
    close(client_sock);
}

int main() {
    int server_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    server_sock = create_socket();

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind_socket(server_sock, &server_addr);
    start_listening(server_sock);
    
    printf("Firewall is running on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        
        printf("Connection accepted from %s\n", inet_ntoa(client_addr.sin_addr));
        handle_connection(client_sock);
    }

    close(server_sock);
    return 0;
}