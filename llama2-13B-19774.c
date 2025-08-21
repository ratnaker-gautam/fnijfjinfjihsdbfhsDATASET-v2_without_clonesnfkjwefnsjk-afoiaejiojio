//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_PKTS 1024
#define MAX_LEN 1500

struct pkt_info {
    char src_ip[16];
    char dst_ip[16];
    short src_port;
    short dst_port;
    char data[MAX_LEN];
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];
    struct pkt_info pkt;

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(1234);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Dragon's Lair Firewall listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the incoming packet
        read(client_sock, buffer, 256);

        // Parse the packet and extract the source and destination IP and ports
        sscanf(buffer, "%15s %15s %hu %hu", pkt.src_ip, pkt.dst_ip, &pkt.src_port, &pkt.dst_port);

        // Check if the packet is from a trusted source
        if (strcmp(pkt.src_ip, "192.168.0.1") != 0) {
            // Block the packet if it's not from a trusted source
            send(client_sock, "Packet dropped due to non-trusted source", 25, 0);
        } else {
            // Allow the packet to pass through
            send(client_sock, "Packet allowed", 25, 0);
        }

        // Close the socket
        close(client_sock);
    }

    return 0;
}