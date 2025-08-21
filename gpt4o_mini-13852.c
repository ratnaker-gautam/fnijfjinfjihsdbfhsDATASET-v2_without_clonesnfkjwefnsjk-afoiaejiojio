//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <sys/socket.h>
#include <errno.h>

#define PACKET_SIZE 64
#define PING_COUNT 5

struct ping_arguments {
    const char *address;
    int ping_id;
};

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

void *ping_host(void *args) {
    struct ping_arguments *ping_args = (struct ping_arguments *)args;
    struct sockaddr_in addr_ping;
    struct icmphdr icmp_hdr;
    int sock_fd;
    char packet[PACKET_SIZE];
    int ping_count = PING_COUNT;

    sock_fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock_fd < 0) {
        perror("Socket Creation Failed");
        pthread_exit(NULL);
    }

    addr_ping.sin_family = AF_INET;
    addr_ping.sin_addr.s_addr = inet_addr(ping_args->address);

    while (ping_count--) {
        memset(&icmp_hdr, 0, sizeof(icmp_hdr));
        icmp_hdr.type = ICMP_ECHO;
        icmp_hdr.un.echo.id = htons(ping_args->ping_id);
        icmp_hdr.un.echo.sequence = htons(PING_COUNT - ping_count);
        icmp_hdr.checksum = checksum(&icmp_hdr, sizeof(icmp_hdr));

        memcpy(packet, &icmp_hdr, sizeof(icmp_hdr));
        int result = sendto(sock_fd, packet, sizeof(icmp_hdr), 0,
                            (struct sockaddr *)&addr_ping, sizeof(addr_ping));

        if (result <= 0) {
            perror("Ping Failed");
            continue;
        }

        char buffer[PACKET_SIZE];
        socklen_t len = sizeof(addr_ping);
        result = recvfrom(sock_fd, buffer, sizeof(buffer), 0,
                          (struct sockaddr *)&addr_ping, &len);

        if (result < 0) {
            perror("No response received");
        } else {
            printf("Received response from %s: %d bytes\n", ping_args->address, result);
        }

        sleep(1); // Pause for 1 second between pings
    }

    close(sock_fd);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address_1> <ip_address_2> ... <ip_address_n>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    pthread_t threads[argc - 1];
    struct ping_arguments args[argc - 1];

    for (int i = 1; i < argc; i++) {
        args[i - 1].address = argv[i];
        args[i - 1].ping_id = i;  // Unique ping_id for each thread

        if (pthread_create(&threads[i - 1], NULL, ping_host, (void *)&args[i - 1]) != 0) {
            perror("Could not create thread");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < argc - 1; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All ping tests completed.\n");
    return 0;
}