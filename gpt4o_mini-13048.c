//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <time.h>
#include <errno.h>

#define PING_PAYLOAD_SIZE 64
#define NUM_PINGS 5
#define MAX_THREADS 5
#define ICMP_ECHO 8

struct ping_data {
    char *address;
    int sequence;
};

unsigned short checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2)
        sum += *buf++;
    if (len == 1)
        sum += *(unsigned char *)buf;
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

void *ping_host(void *data) {
    struct ping_data *pingData = (struct ping_data *)data;
    struct sockaddr_in addr;
    struct icmp *icmp_pkt;
    int sockfd;
    char packet[PING_PAYLOAD_SIZE];
    struct timespec start_time, end_time;
    int response;

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(pingData->address);

    for (int i = 0; i < NUM_PINGS; i++) {
        memset(packet, 0, sizeof(packet));
        icmp_pkt = (struct icmp *)packet;
        icmp_pkt->icmp_type = ICMP_ECHO;
        icmp_pkt->icmp_code = 0;
        icmp_pkt->icmp_seq = pingData->sequence++;
        icmp_pkt->icmp_id = getpid();
        icmp_pkt->icmp_cksum = checksum(icmp_pkt, sizeof(packet));

        clock_gettime(CLOCK_MONOTONIC, &start_time);
        response = sendto(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)&addr, sizeof(addr));
        if (response < 0) {
            perror("Send failed");
            continue;
        }

        socklen_t len = sizeof(addr);
        response = recvfrom(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)&addr, &len);
        clock_gettime(CLOCK_MONOTONIC, &end_time);
        
        if (response < 0) {
            perror("Receive failed");
            continue;
        }

        long time_taken = (end_time.tv_sec - start_time.tv_sec) * 1000 + 
                          (end_time.tv_nsec - start_time.tv_nsec) / 1000000;
        printf("Ping to %s: %ld ms\n", pingData->address, time_taken);
        usleep(1000000); // Wait 1 second before the next ping
    }

    close(sockfd);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    pthread_t threads[MAX_THREADS];
    struct ping_data thread_data[MAX_THREADS];
    int num_threads = (argc - 1 > MAX_THREADS) ? MAX_THREADS : argc - 1;

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].address = argv[i + 1];
        thread_data[i].sequence = 1;
        if (pthread_create(&threads[i], NULL, ping_host, (void *)&thread_data[i]) != 0) {
            perror("Thread creation failed");
            return 1;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}