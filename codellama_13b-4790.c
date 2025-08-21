//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: introspective
// NetworkPingTest.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PING_TIMEOUT 1000
#define PING_TTL 64

struct ping_data {
    uint32_t seq_no;
    uint32_t recv_time;
};

struct sockaddr_in ping_dest;

int ping_sock;

void ping_send(void) {
    struct icmp_header {
        uint8_t type;
        uint8_t code;
        uint16_t checksum;
        uint16_t id;
        uint16_t seq_no;
    };

    struct icmp_header icmp_header;

    icmp_header.type = 8;
    icmp_header.code = 0;
    icmp_header.checksum = 0;
    icmp_header.id = getpid();
    icmp_header.seq_no = 1;

    sendto(ping_sock, &icmp_header, sizeof(icmp_header), 0, (struct sockaddr *)&ping_dest, sizeof(ping_dest));
}

void ping_recv(void) {
    struct icmp_header {
        uint8_t type;
        uint8_t code;
        uint16_t checksum;
        uint16_t id;
        uint16_t seq_no;
    };

    struct icmp_header icmp_header;

    recvfrom(ping_sock, &icmp_header, sizeof(icmp_header), 0, (struct sockaddr *)&ping_dest, sizeof(ping_dest));

    if (icmp_header.type == 0 && icmp_header.code == 0) {
        printf("Received ping packet from %s\n", inet_ntoa(ping_dest.sin_addr));
    } else {
        printf("Error in receiving ping packet\n");
    }
}

int main(int argc, char *argv[]) {
    int i;

    if (argc != 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    ping_sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (ping_sock == -1) {
        printf("Error in creating socket\n");
        return 1;
    }

    ping_dest.sin_family = AF_INET;
    ping_dest.sin_port = 0;
    ping_dest.sin_addr.s_addr = inet_addr(argv[1]);

    for (i = 0; i < 10; i++) {
        ping_send();
        ping_recv();
        sleep(1);
    }

    close(ping_sock);

    return 0;
}