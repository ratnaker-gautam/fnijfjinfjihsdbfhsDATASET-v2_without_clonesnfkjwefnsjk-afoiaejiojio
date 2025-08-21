//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <pthread.h>

#define BUF_SIZE 65536
#define PORT 12345

// Define a structure to hold statistics for QoS
typedef struct {
    int total_packets;
    int lost_packets;
    int packet_size;
    pthread_mutex_t mutex;
} QoSStats;

// Global QoS statistics
QoSStats qos_stats;

// Function prototypes
void* receive_packets(void* arg);
void print_statistics();

int main() {
    // Initialize QoS statistics
    qos_stats.total_packets = 0;
    qos_stats.lost_packets = 0;
    qos_stats.packet_size = 0;
    pthread_mutex_init(&qos_stats.mutex, NULL);

    // Create a UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up socket address structure
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Socket bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Start a thread to receive packets
    pthread_t recv_thread;
    if (pthread_create(&recv_thread, NULL, receive_packets, (void*)&sockfd) != 0) {
        perror("Failed to create receiving thread");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Main loop to print statistics periodically
    while (1) {
        sleep(5);
        print_statistics();
    }

    // Clean up
    pthread_join(recv_thread, NULL);
    close(sockfd);
    pthread_mutex_destroy(&qos_stats.mutex);
    return 0;
}

// Function to receive packets
void* receive_packets(void* arg) {
    int sockfd = *(int*)arg;
    unsigned char buffer[BUF_SIZE];
    struct sockaddr_in sender_addr;
    socklen_t addr_len = sizeof(sender_addr);

    while (1) {
        // Receive packets
        ssize_t bytes_received = recvfrom(sockfd, buffer, BUF_SIZE, 0,
                                          (struct sockaddr*)&sender_addr, &addr_len);
        if (bytes_received < 0) {
            perror("Packet receive failed");
            continue;
        }

        // Lock the mutex to update stats
        pthread_mutex_lock(&qos_stats.mutex);
        qos_stats.total_packets++;
        qos_stats.packet_size = bytes_received;
        pthread_mutex_unlock(&qos_stats.mutex);
    }
    return NULL;
}

// Function to print QoS statistics
void print_statistics() {
    pthread_mutex_lock(&qos_stats.mutex);
    printf("Total Packets: %d\n", qos_stats.total_packets);
    printf("Lost Packets: %d\n", qos_stats.lost_packets);
    printf("Last Packet Size: %d bytes\n", qos_stats.packet_size);
    pthread_mutex_unlock(&qos_stats.mutex);
}