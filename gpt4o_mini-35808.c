//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <signal.h>
#include <errno.h>
#include <time.h>

#define PACKET_SIZE 64
#define MAX_WAIT_TIME 1
#define N_PACKETS 10

int icmp_socket;
int sent_packets = 0;
int received_packets = 0;

struct icmp_packet {
    struct icmp header;
    char msg[PACKET_SIZE - sizeof(struct icmp)];
};

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nExiting... Sent: %d, Received: %d\n", sent_packets, received_packets);
        close(icmp_socket);
        exit(0);
    }
}

unsigned short checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2) {
        sum += *buf++;
    }
    if (len == 1) {
        sum += *(unsigned char *)buf;
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

void send_ping(const char *ip_addr) {
    struct sockaddr_in addr;
    struct icmp_packet packet;
    struct timespec start, end;

    memset(&packet, 0, sizeof(packet));
    packet.header.icmp_type = ICMP_ECHO;
    packet.header.icmp_seq = htons(sent_packets++);
    packet.header.icmp_id = htons(getpid());
    packet.header.icmp_cksum = checksum(&packet, sizeof(packet));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_addr);

    clock_gettime(CLOCK_MONOTONIC, &start);
    if (sendto(icmp_socket, &packet, sizeof(packet), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0) {
        perror("Failed to send packet");
    } else {
        sent_packets++;
    }

    // Wait for response
    received_packets++;
    struct sockaddr_in r_addr;
    socklen_t addr_len = sizeof(r_addr);
    char buffer[PACKET_SIZE];
    int timeout = MAX_WAIT_TIME * 1000;

    while (timeout > 0 && received_packets > 0) {
        if (recvfrom(icmp_socket, buffer, sizeof(buffer), 0, (struct sockaddr *)&r_addr, &addr_len) > 0) {
            clock_gettime(CLOCK_MONOTONIC, &end);
            long elapsed = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_nsec - start.tv_nsec) / 1000000;
            printf("Reply from %s: time=%ld ms\n", ip_addr, elapsed);
            return;
        }
        usleep(1000);
        timeout -= 1;
    }
    printf("Request timed out.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    signal(SIGINT, signal_handler);

    icmp_socket = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (icmp_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        send_ping(argv[1]);
        sleep(1); // Delay between pings
    }

    close(icmp_socket);
    return 0;
}