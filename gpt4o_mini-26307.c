//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 1024
#define PORT 8080
#define LOG_FILE "intrusion_log.txt"

typedef struct {
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];
    int source_port;
    int dest_port;
    char protocol[10];
    char payload[MAX_PACKET_SIZE];
} Packet;

// Function to log suspicious activity
void log_activity(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Unable to open log file");
        return;
    }
    fprintf(log_file, "%s\n", message);
    fclose(log_file);
}

// Function to analyze packets for suspicious patterns
bool analyze_packet(const Packet *packet) {
    // Simple example: detect if the destination port is 80 (HTTP)
    if(packet->dest_port == 80) {
        char log_message[256];
        sprintf(log_message, "Suspicious Activity Detected: Source IP %s, Dest IP %s, Port %d",
                packet->source_ip, packet->dest_ip, packet->dest_port);
        log_activity(log_message);
        return true;
    }
    return false;
}

// Function to read packets (simulate packet capture)
void read_packets() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Creating a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Preparing the sockaddr_in structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Infinite loop to read packets
    while (true) {
        Packet packet;
        socklen_t addrlen = sizeof(server_addr);
        ssize_t num_bytes = recvfrom(sockfd, &packet, sizeof(packet), 0,
                                      (struct sockaddr *)&server_addr, &addrlen);
        if (num_bytes < 0) {
            perror("Error receiving data");
            continue;
        }

        // Analyze received packet
        if (analyze_packet(&packet)) {
            printf("Suspicious packet detected and logged.\n");
        } else {
            printf("Regular packet received from %s to %s on port %d\n",
                   packet.source_ip, packet.dest_ip, packet.dest_port);
        }
    }

    // Cleanup
    close(sockfd);
}

// Main function
int main() {
    printf("Starting Intrusion Detection System...\n");
    read_packets();
    return 0;
}