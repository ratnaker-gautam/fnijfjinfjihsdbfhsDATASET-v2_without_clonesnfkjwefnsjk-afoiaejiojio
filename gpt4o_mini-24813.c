//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <errno.h>

#define MAX_PING_TIMEOUT 3
#define PACKET_SIZE 64
#define PING_COUNT 5
#define MAX_RECEIVED 10

int keep_running = 1;

void handle_sigint(int sig) {
    keep_running = 0;
}

void print_usage(const char *program_name) {
    printf("Usage: %s <hostname>\n", program_name);
}

int create_raw_socket() {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Failed to create raw socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

unsigned short checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2)
        sum += *buf++;
    if (len == 1)
        sum += *(unsigned char *) buf;

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;

    return result;
}

void ping(const char *hostname) {
    struct sockaddr_in addr;
    struct icmp {
        unsigned char code;
        unsigned char type;
        unsigned short checksum;
        unsigned short id;
        unsigned short sequence;
    } packet;
    
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(hostname);

    int sockfd = create_raw_socket();

    packet.type = 8; // ICMP Echo Request
    packet.code = 0;
    packet.id = htons(getpid());
    packet.sequence = htons(1);
    packet.checksum = 0;
    packet.checksum = checksum(&packet, sizeof(packet));

    for (int i = 0; i < PING_COUNT && keep_running; i++) {
        printf("[Scavenger] Sending ping to %s...\n", hostname);
        if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *) &addr, sizeof(addr)) <= 0) {
            perror("Ping failed");
            break;
        }

        struct sockaddr_in r_addr;
        socklen_t len = sizeof(r_addr);
        char buffer[PACKET_SIZE];

        if (recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &r_addr, &len) > 0) {
            printf("[Scavenger] Respond from %s: Packet received.\n", hostname);
        } else {
            printf("[Scavenger] No response from %s...\n", hostname);
        }
        usleep(1000000); // Sleep for 1 second
        packet.sequence++;
        packet.checksum = 0;
        packet.checksum = checksum(&packet, sizeof(packet));
    }

    close(sockfd);
    printf("[Scavenger] Scavenging completed.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    signal(SIGINT, handle_sigint);

    const char *hostname = argv[1];
    ping(hostname);

    return EXIT_SUCCESS;
}