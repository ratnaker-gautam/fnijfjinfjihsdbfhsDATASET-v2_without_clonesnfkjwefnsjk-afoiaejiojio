//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <time.h>

#define PACKET_COUNT 100
#define BUFFER_SIZE 1500

struct packet_data {
    struct sockaddr_in addr;
    char buffer[BUFFER_SIZE];
    struct timespec timestamp;
};

volatile sig_atomic_t stop_monitoring = 0;

void handle_signal(int signal) {
    stop_monitoring = 1;
}

void print_packet_statistics(struct packet_data packets[], int count) {
    printf("\nPacket Statistics:\n");
    printf("-----------------------------------------------------------\n");
    printf("%-20s %-20s %-20s\n", "Source IP", "Destination IP", "Time (ms)");

    for (int i = 0; i < count; i++) {
        char src[INET_ADDRSTRLEN];
        char dst[INET_ADDRSTRLEN];

        inet_ntop(AF_INET, &packets[i].addr.sin_addr, dst, sizeof(dst));
        sprintf(src, "%s", "Not Captured");
        
        long time_spent = packets[i].timestamp.tv_sec * 1000 + packets[i].timestamp.tv_nsec / 1000000;
        printf("%-20s %-20s %-20ld\n", src, dst, time_spent);
    }
}

void monitor_network_qos() {
    int sock_fd;
    struct packet_data packets[PACKET_COUNT];
    int count = 0;

    sock_fd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    signal(SIGINT, handle_signal);

    while (!stop_monitoring && count < PACKET_COUNT) {
        struct sockaddr_in addr;
        socklen_t addr_len = sizeof(addr);
        ssize_t bytes_received = recvfrom(sock_fd, packets[count].buffer, BUFFER_SIZE, 0, (struct sockaddr*)&addr, &addr_len);
        if (bytes_received < 0) {
            perror("Packet capture failed");
            continue;
        }

        packets[count].addr = addr;
        clock_gettime(CLOCK_MONOTONIC, &packets[count].timestamp);
        count++;
    }

    close(sock_fd);
    print_packet_statistics(packets, count);
}

int main() {
    printf("Starting Network Quality of Service Monitor...\n");
    monitor_network_qos();
    printf("Stopping the monitor.\n");

    return 0;
}