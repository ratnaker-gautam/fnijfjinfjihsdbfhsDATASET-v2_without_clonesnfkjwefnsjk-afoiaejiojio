//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PING_PORT 33434

struct ping_packet {
    uint16_t seq;
    uint16_t checksum;
    uint32_t timestamp;
    char data[1024];
};

static uint16_t checksum(void *data, int len)
{
    uint16_t *p = data;
    uint32_t sum = 0;
    int i;

    for (i = 0; i < len / 2; i++) {
        sum += *p++;
    }

    if (len % 2) {
        sum += (uint16_t)*p;
    }

    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    return ~sum;
}

static void send_ping(int sock, struct sockaddr_in *addr)
{
    struct ping_packet packet;
    socklen_t addrlen = sizeof(*addr);

    packet.seq = rand();
    packet.timestamp = time(NULL);
    packet.checksum = checksum(&packet, sizeof(packet));

    if (sendto(sock, &packet, sizeof(packet), 0, (struct sockaddr *)addr, addrlen) < 0) {
        perror("sendto");
        exit(1);
    }
}

static void recv_ping(int sock, struct sockaddr_in *addr)
{
    struct ping_packet packet;
    socklen_t addrlen = sizeof(*addr);

    if (recvfrom(sock, &packet, sizeof(packet), 0, (struct sockaddr *)addr, &addrlen) < 0) {
        perror("recvfrom");
        exit(1);
    }

    if (packet.checksum != checksum(&packet, sizeof(packet))) {
        printf("Checksum error\n");
        return;
    }

    printf("Ping from %s: seq=%d, time=%ldms\n", inet_ntoa(addr->sin_addr), packet.seq, time(NULL) - packet.timestamp);
}

int main(int argc, char **argv)
{
    struct sockaddr_in addr;
    int sock;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip address>\n", argv[0]);
        exit(1);
    }

    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PING_PORT);
    if (inet_aton(argv[1], &addr.sin_addr) == 0) {
        perror("inet_aton");
        exit(1);
    }

    while (1) {
        send_ping(sock, &addr);
        recv_ping(sock, &addr);
        sleep(1);
    }

    close(sock);
    return 0;
}