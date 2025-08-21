//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_ICMP_SIZE  512
#define MAX_BUFFER_SIZE 1500

struct icmp_header {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t id;
    uint16_t sequence;
};

struct ping {
    struct icmp_header header;
    char data[MAX_ICMP_SIZE - sizeof(struct icmp_header)];
};

struct statistics {
    uint32_t sent;
    uint32_t received;
    uint32_t lost;
    uint32_t min;
    uint32_t max;
    uint32_t avg;
};

static void usage(char *argv)
{
    fprintf(stderr, "Usage: %s <ip_address> <ttl> <count>\n", argv);
    exit(1);
}

static uint16_t checksum(uint16_t *buf, size_t len)
{
    uint32_t sum = 0;
    while (len > 1) {
        sum += *buf++;
        len -= 2;
    }
    if (len) {
        sum += *(uint8_t *)buf;
    }
    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }
    return ~sum;
}

static int send_ping(int sockfd, struct sockaddr_in *addr, uint16_t ttl, uint8_t seq)
{
    struct ping *ping;
    ssize_t sent;

    ping = calloc(1, sizeof(struct ping));
    if (!ping) {
        return -1;
    }

    ping->header.type = 8;
    ping->header.code = 0;
    ping->header.id = getpid() & 0xffff;
    ping->header.sequence = seq;
    ping->header.checksum = 0;
    memcpy(ping->data, &ping->header, sizeof(struct icmp_header));
    ping->header.checksum = checksum((uint16_t *)ping, sizeof(struct ping));

    if (setsockopt(sockfd, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) < 0) {
        free(ping);
        return -1;
    }

    sent = sendto(sockfd, ping, sizeof(struct ping), 0, (struct sockaddr *)addr, sizeof(struct sockaddr_in));
    free(ping);
    return sent;
}

static int recv_ping(int sockfd, struct sockaddr_in *addr, struct statistics *stats, uint32_t timeout)
{
    struct timeval tv;
    fd_set rfds;
    struct pollfd pfd;
    struct ping ping;
    socklen_t len;
    ssize_t recv;

    while (1) {
        FD_ZERO(&rfds);
        FD_SET(sockfd, &rfds);
        tv.tv_sec = timeout / 1000;
        tv.tv_usec = (timeout % 1000) * 1000;
        pfd.fd = sockfd;
        pfd.events = POLLIN;

        switch (poll(&pfd, 1, tv.tv_sec * 1000 + tv.tv_usec / 1000)) {
        case 1:
            len = sizeof(struct sockaddr_in);
            recv = recvfrom(sockfd, &ping, sizeof(struct ping), 0, (struct sockaddr *)addr, &len);
            if (recv < 0) {
                return -1;
            }
            if (recv == sizeof(struct ping) && ping.header.type == 0) {
                if (ping.header.id == (getpid() & 0xffff) && ping.header.sequence == stats->sent) {
                    stats->received++;
                    stats->avg += ping.header.id;
                    if (!stats->min || stats->min > ping.header.id) {
                        stats->min = ping.header.id;
                    }
                    if (stats->max < ping.header.id) {
                        stats->max = ping.header.id;
                    }
                    return 0;
                }
            }
            break;
        case 0:
            stats->lost++;
            return -1;
        default:
            return -1;
        }
    }
}

int main(int argc, char *argv[])
{
    struct sockaddr_in addr;
    struct statistics stats;
    int sockfd;
    uint32_t timeout, ttl, count, seq;

    if (argc != 4) {
        usage(argv[0]);
    }

    inet_pton(AF_INET, argv[1], &addr.sin_addr);
    addr.sin_family = AF_INET;
    addr.sin_port = 0;

    ttl = strtoul(argv[2], NULL, 10);
    count = strtoul(argv[3], NULL, 10);
    timeout = count * 1000;

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    seq = 1;
    stats.sent = 0;
    stats.received = 0;
    stats.lost = 0;
    stats.min = 0xffffffff;
    stats.max = 0;
    stats.avg = 0;

    while (count--) {
        if (send_ping(sockfd, &addr, ttl, seq) < 0) {
            perror("sendto");
            close(sockfd);
            return 1;
        }
        stats.sent++;
        if (recv_ping(sockfd, &addr, &stats, timeout) < 0) {
            printf("timeout\n");
        }
        seq++;
    }

    if (stats.sent) {
        printf("Sent: %u\n", stats.sent);
        printf("Received: %u\n", stats.received);
        printf("Lost: %u\n", stats.lost);
        printf("Min: %u ms\n", stats.min);
        printf("Max: %u ms\n", stats.max);
        printf("Avg: %u ms\n", stats.avg / stats.received);
    }

    close(sockfd);
    return 0;
}