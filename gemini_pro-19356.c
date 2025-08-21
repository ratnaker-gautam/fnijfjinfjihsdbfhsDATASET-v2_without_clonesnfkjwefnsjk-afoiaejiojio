//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define ICMP_HEADER_SIZE  8
#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY   0

typedef struct {
    unsigned char type;
    unsigned char code;
    unsigned short checksum;
    unsigned short identifier;
    unsigned short sequence_number;
    char data[0];
} icmp_header;

int create_icmp_socket() {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }
    return sockfd;
}

void build_icmp_header(icmp_header *icmp, unsigned short identifier, unsigned short sequence_number) {
    icmp->type = ICMP_ECHO_REQUEST;
    icmp->code = 0;
    icmp->checksum = 0;
    icmp->identifier = identifier;
    icmp->sequence_number = sequence_number;
    memset(icmp->data, 0, sizeof(icmp->data));
}

unsigned short checksum(void *data, int len) {
    unsigned short *buf = data;
    unsigned int sum = 0;
    while (len > 1) {
        sum += *buf++;
        len -= 2;
    }
    if (len) {
        sum += *(unsigned char *)buf;
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum += (sum >> 16);
    return ~sum;
}

int send_icmp_packet(int sockfd, struct sockaddr_in *addr, icmp_header *icmp) {
    icmp->checksum = checksum(icmp, sizeof(*icmp) + sizeof(icmp->data));
    ssize_t bytes_sent = sendto(sockfd, icmp, sizeof(*icmp) + sizeof(icmp->data), 0, (struct sockaddr *)addr, sizeof(*addr));
    if (bytes_sent < 0) {
        perror("sendto");
        return -1;
    }
    return 0;
}

int receive_icmp_packet(int sockfd, struct sockaddr_in *addr, icmp_header *icmp) {
    socklen_t addr_len = sizeof(*addr);
    ssize_t bytes_received = recvfrom(sockfd, icmp, sizeof(*icmp) + sizeof(icmp->data), 0, (struct sockaddr *)addr, &addr_len);
    if (bytes_received < 0) {
        perror("recvfrom");
        return -1;
    }
    return 0;
}

void print_icmp_reply(icmp_header *icmp) {
    printf("Received ICMP reply:\n");
    printf("  Type: %d\n", icmp->type);
    printf("  Code: %d\n", icmp->code);
    printf("  Checksum: %d\n", icmp->checksum);
    printf("  Identifier: %d\n", icmp->identifier);
    printf("  Sequence number: %d\n", icmp->sequence_number);
    printf("  Data: %s\n", icmp->data);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <destination IP address>\n", argv[0]);
        return 1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);

    int sockfd = create_icmp_socket();
    if (sockfd < 0) {
        return 1;
    }

    icmp_header icmp;
    build_icmp_header(&icmp, 0, 0);

    time_t start_time = time(NULL);
    if (send_icmp_packet(sockfd, &addr, &icmp) < 0) {
        return 1;
    }

    while (1) {
        if (receive_icmp_packet(sockfd, &addr, &icmp) < 0) {
            return 1;
        }

        if (icmp.type == ICMP_ECHO_REPLY) {
            print_icmp_reply(&icmp);
            break;
        }
    }

    time_t end_time = time(NULL);
    long elapsed_time = end_time - start_time;
    printf("Round-trip time: %ld ms\n", elapsed_time * 1000);

    close(sockfd);
    return 0;
}