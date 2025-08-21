//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>
#include <math.h>

// Constants
#define DEFAULT_HOSTNAME "www.google.com"
#define MAX_PING_SIZE 64
#define MAX_PING_COUNT 4

// Packet Structure
typedef struct {
    uint16_t seq_num;
    uint32_t timestamp;
    char data[MAX_PING_SIZE - 8];
} ping_packet;

// Global Variables
int sockfd;
struct sockaddr_in dest_addr;
struct timespec start, end;

// Function Prototypes
void send_ping(int seq_num, char *data);
void recv_ping(int seq_num);
void print_results(int seq_num, double rtt);
void cleanup();

// Signal Handler
void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("Ctrl+C pressed, exiting...\n");
        cleanup();
        exit(0);
    }
}

int main(int argc, char **argv) {
    char *hostname = NULL;
    int ping_count = 1;
    int opt;

    // Parse command-line arguments
    while ((opt = getopt(argc, argv, "h:c:")) != -1) {
        switch (opt) {
            case 'h':
                hostname = optarg;
                break;
            case 'c':
                ping_count = atoi(optarg);
                if (ping_count <= 0) {
                    printf("Invalid ping count: %d\n", ping_count);
                    return 1;
                }
                break;
            default:
                printf("Usage: %s [-h hostname] [-c count]\n", argv[0]);
                return 1;
        }
    }

    // Set the default hostname if not specified
    if (hostname == NULL) {
        hostname = DEFAULT_HOSTNAME;
    }

    // Initialize the socket
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Resolve the hostname
    struct hostent *hostent = gethostbyname(hostname);
    if (hostent == NULL) {
        printf("gethostbyname: %s\n", hostname);
        return 1;
    }

    // Set the destination address
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_addr = *(struct in_addr *)hostent->h_addr_list[0];

    // Register signal handler
    signal(SIGINT, signal_handler);

    // Send and receive ping packets
    for (int i = 0; i < ping_count; i++) {
        printf("Sending ping %d...\n", i + 1);
        send_ping(i, "Hello, world!");
        recv_ping(i);
        printf("\n");
    }

    // Cleanup and exit
    cleanup();
    return 0;
}

// Send a ping packet
void send_ping(int seq_num, char *data) {
    ping_packet packet;

    // Fill in the packet fields
    packet.seq_num = htons(seq_num);
    packet.timestamp = htonl(time(NULL));
    strcpy(packet.data, data);

    // Send the packet
    if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0) {
        perror("sendto");
    }

    // Start the timer
    clock_gettime(CLOCK_MONOTONIC, &start);
}

// Receive a ping packet
void recv_ping(int seq_num) {
    ping_packet packet;
    socklen_t addrlen = sizeof(dest_addr);

    // Receive the packet
    if (recvfrom(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&dest_addr, &addrlen) < 0) {
        perror("recvfrom");
        return;
    }

    // Stop the timer
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Calculate the round-trip time
    double rtt = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;

    // Print the results
    print_results(seq_num, rtt);
}

// Print the results of a ping packet
void print_results(int seq_num, double rtt) {
    printf("Received ping %d: rtt = %.3f ms\n", seq_num + 1, rtt);
}

// Cleanup and close the socket
void cleanup() {
    close(sockfd);
}