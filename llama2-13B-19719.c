//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/ip6.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <sys/select.h>

#define MAX_CLIENTS 100
#define MAX_PACKET_SIZE 1024

struct client_t {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

void handle_connection(int sock);
void handle_udp(int sock, struct sockaddr_in *client_addr);
void handle_tcp(int sock, struct sockaddr_in *client_addr);

int main(int argc, char *argv[]) {
    // Initialize firewall
    printf("Crazy Firewall v1.0\n");
    struct client_t clients[MAX_CLIENTS];
    int client_count = 0;

    // Listen for incoming connections
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    printf("Listening on port %d...\n", listen_sock);

    // Loop indefinitely, handling incoming connections
    while (1) {
        // Accept incoming connection
        int client_sock = accept(listen_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Print client IP address and port
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getsockname(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        printf("New client connected from IP %s port %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle incoming packets
        handle_connection(client_sock);

        // Close client socket
        close(client_sock);
    }

    return 0;
}

void handle_connection(int sock) {
    // Read client packet
    char packet[MAX_PACKET_SIZE];
    ssize_t bytes_read = recv(sock, packet, MAX_PACKET_SIZE, 0);
    if (bytes_read < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Check if packet is a UDP or TCP packet
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    getpeername(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_addr.sin_port == htons(2222)) {
        // Handle UDP packet
        handle_udp(sock, &client_addr);
    } else if (client_addr.sin_port == htons(8080)) {
        // Handle TCP packet
        handle_tcp(sock, &client_addr);
    } else {
        // Drop packet
        printf("Unknown port %d\n", ntohs(client_addr.sin_port));
        close(sock);
        return;
    }
}

void handle_udp(int sock, struct sockaddr_in *client_addr) {
    // Print UDP packet
    printf("Received UDP packet from IP %s port %d\n",
        inet_ntoa(client_addr->sin_addr), ntohs(client_addr->sin_port));

    // Drop packet
    close(sock);
}

void handle_tcp(int sock, struct sockaddr_in *client_addr) {
    // Print TCP packet
    printf("Received TCP packet from IP %s port %d\n",
        inet_ntoa(client_addr->sin_addr), ntohs(client_addr->sin_port));

    // Establish connection
    char buffer[1024];
    ssize_t bytes_written = send(sock, "Hello, client!", 13, 0);
    if (bytes_written < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Close connection
    close(sock);
}