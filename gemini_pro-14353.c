//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0
#define ICMP_MINLEN 8

typedef struct {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t id;
    uint16_t seq;
    uint32_t timestamp;
    uint8_t data[0];
} icmp_hdr;

typedef struct {
    uint32_t saddr;
    uint32_t daddr;
    uint8_t zero;
    uint8_t protocol;
    uint16_t length;
    uint8_t data[0];
} ip_hdr;

typedef struct {
    ip_hdr ip;
    icmp_hdr icmp;
} ping_pkt;

uint16_t checksum(uint8_t *data, int len) {
    uint32_t sum = 0;
    for (int i = 0; i < len; i += 2) {
        sum += (data[i] << 8) | data[i + 1];
        if (sum & 0xffff0000) {
            sum = (sum & 0xffff) + (sum >> 16);
        }
    }
    return ~sum;
}

void send_ping(int sock, struct sockaddr_in *addr, int seq) {
    ping_pkt pkt;
    pkt.ip.saddr = 0;
    pkt.ip.daddr = addr->sin_addr.s_addr;
    pkt.ip.zero = 0;
    pkt.ip.protocol = IPPROTO_ICMP;
    pkt.ip.length = htons(sizeof(ping_pkt));
    pkt.icmp.type = ICMP_ECHO_REQUEST;
    pkt.icmp.code = 0;
    pkt.icmp.checksum = 0;
    pkt.icmp.id = htons(getpid());
    pkt.icmp.seq = htons(seq);
    pkt.icmp.timestamp = htonl(time(NULL));
    pkt.icmp.checksum = checksum((uint8_t *)&pkt, sizeof(ping_pkt));
    sendto(sock, (void *)&pkt, sizeof(pkt), 0, (struct sockaddr *)addr, sizeof(*addr));
}

void recv_ping(int sock, int seq) {
    ping_pkt pkt;
    socklen_t len = sizeof(pkt);
    struct sockaddr_in addr;
    int ret = recvfrom(sock, (void *)&pkt, sizeof(pkt), 0, (struct sockaddr *)&addr, &len);
    if (ret < 0) {
        perror("recvfrom");
        return;
    }
    if (ret < ICMP_MINLEN) {
        printf("invalid packet\n");
        return;
    }
    if (pkt.icmp.type != ICMP_ECHO_REPLY) {
        printf("invalid packet type\n");
        return;
    }
    if (pkt.icmp.id != htons(getpid())) {
        printf("invalid packet id\n");
        return;
    }
    if (pkt.icmp.seq != htons(seq)) {
        printf("invalid packet sequence\n");
        return;
    }
    printf("reply from %s: seq=%d time=%d ms\n", inet_ntoa(addr.sin_addr), seq, (ntohl(pkt.icmp.timestamp) - time(NULL)) * 1000);
}

int main(int argc, char **argv) {
    int sock, ret;
    struct sockaddr_in addr;
    struct hostent *host;
    if (argc < 2) {
        printf("usage: %s hostname\n", argv[0]);
        return 1;
    }
    host = gethostbyname(argv[1]);
    if (host == NULL) {
        printf("invalid hostname\n");
        return 1;
    }
    sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        return 1;
    }
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = ((struct in_addr *)host->h_addr)->s_addr;
    for (int i = 0; i < 5; i++) {
        send_ping(sock, &addr, i);
        usleep(100000);
        recv_ping(sock, i);
    }
    close(sock);
    return 0;
}