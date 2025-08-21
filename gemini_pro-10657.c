//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Donald Knuth
// C Network Quality of Service (QoS) Monitor Example Program in the Donald Knuth Style

// A quick hack to silence that pesky compiler warning.
#define UNUSED(x) (void)(x)

// Preamble: A plethora of essential headers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip_icmp.h>
#include <netinet/ip.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>

// A collection of constants, for the sake of clarity.
#define PACKET_SIZE 56
#define ICMP_ECHO_REQUEST 0x8
#define ICMP_ECHO_REPLY 0x0
#define MAX_HOPS 30
#define TIMEOUT 1000000

// A structure to encapsulate the ICMP header.
typedef struct icmp_header {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t id;
    uint16_t sequence;
} icmp_header;

// A structure to store the QoS metrics.
typedef struct qos_metrics {
    double round_trip_time;
    int packet_loss;
} qos_metrics;

// A global variable to store the QoS metrics.
qos_metrics metrics;

// A function to calculate the checksum of an ICMP packet.
uint16_t calculate_checksum(void *buffer, int length) {
    uint16_t sum = 0;
    uint16_t *words = (uint16_t *)buffer;
    int count = length / 2;

    while (count--) {
        sum += *words++;
    }

    if (length % 2) {
        sum += *(uint8_t *)words;
    }

    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    return ~sum;
}

// A function to create an ICMP echo request packet.
void create_packet(char *buffer) {
    icmp_header *icmp = (icmp_header *)buffer;

    icmp->type = ICMP_ECHO_REQUEST;
    icmp->code = 0;
    icmp->checksum = 0;
    icmp->id = getpid();
    icmp->sequence = 0;

    icmp->checksum = calculate_checksum(buffer, PACKET_SIZE);
}

// A function to send an ICMP echo request packet.
int send_packet(int sockfd, struct sockaddr_in *addr) {
    char buffer[PACKET_SIZE];

    create_packet(buffer);

    ssize_t bytes_sent = sendto(sockfd, buffer, PACKET_SIZE, 0, (struct sockaddr *)addr, sizeof(*addr));

    if (bytes_sent < 0) {
        perror("sendto");
        return -1;
    }

    return 0;
}

// A function to receive an ICMP echo reply packet.
int receive_packet(int sockfd, struct sockaddr_in *addr) {
    char buffer[PACKET_SIZE];
    socklen_t addr_len = sizeof(*addr);

    ssize_t bytes_received = recvfrom(sockfd, buffer, PACKET_SIZE, 0, (struct sockaddr *)addr, &addr_len);

    if (bytes_received < 0) {
        perror("recvfrom");
        return -1;
    }

    icmp_header *icmp = (icmp_header *)buffer;

    if (icmp->type == ICMP_ECHO_REPLY && icmp->id == getpid()) {
        return 0;
    }

    return -1;
}

// A function to measure the round-trip time of an ICMP echo request packet.
double measure_round_trip_time(int sockfd, struct sockaddr_in *addr) {
    struct timespec start, end;

    if (clock_gettime(CLOCK_MONOTONIC, &start) < 0) {
        perror("clock_gettime");
        return -1.0;
    }

    if (send_packet(sockfd, addr) < 0) {
        return -1.0;
    }

    if (receive_packet(sockfd, addr) < 0) {
        return -1.0;
    }

    if (clock_gettime(CLOCK_MONOTONIC, &end) < 0) {
        perror("clock_gettime");
        return -1.0;
    }

    double time_elapsed = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;

    return time_elapsed;
}

// A function to measure the packet loss of an ICMP echo request packet.
int measure_packet_loss(int sockfd, struct sockaddr_in *addr) {
    int packets_sent = 0;
    int packets_received = 0;

    for (int i = 0; i < MAX_HOPS; i++) {
        packets_sent++;

        if (send_packet(sockfd, addr) < 0) {
            break;
        }

        if (receive_packet(sockfd, addr) < 0) {
            continue;
        }

        packets_received++;
    }

    return 100 - (packets_received * 100) / packets_sent;
}

// A function to print the QoS metrics.
void print_metrics() {
    printf("Round-trip time: %.3f ms\n", metrics.round_trip_time);
    printf("Packet loss: %d%%\n", metrics.packet_loss);
}

// A function to monitor the QoS of a network connection.
// A "char *host" argument is accepted to specify the host to monitor.
void monitor(char *host) {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);

    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(host);
    addr.sin_port = htons(0);

    while (1) {
        metrics.round_trip_time = measure_round_trip_time(sockfd, &addr);

        if (metrics.round_trip_time < 0) {
            perror("measure_round_trip_time");
            break;
        }

        metrics.packet_loss = measure_packet_loss(sockfd, &addr);

        if (metrics.packet_loss < 0) {
            perror("measure_packet_loss");
            break;
        }

        print_metrics();

        sleep(1);
    }

    close(sockfd);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    monitor(argv[1]);

    return EXIT_SUCCESS;
}