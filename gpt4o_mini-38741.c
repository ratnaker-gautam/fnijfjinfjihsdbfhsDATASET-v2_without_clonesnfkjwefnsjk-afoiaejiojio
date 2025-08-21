//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>

#define BUFSIZE 8192
#define LOGFILE "firewall.log"

void log_event(const char *event) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(log_file, "%s: %s\n", event, ctime(&(time_t){time(NULL)}));
    fclose(log_file);
}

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

int packet_filter(char *buffer, int size) {
    struct iphdr *ip_header = (struct iphdr *) buffer;
    struct tcphdr *tcp_header = (struct tcphdr *) (buffer + sizeof(struct iphdr));

    // Simple rule: block incoming TCP packets on port 80 (HTTP)
    if (ip_header->protocol == IPPROTO_TCP && ntohs(tcp_header->dest) == 80) {
        log_event("Blocked packet on port 80");
        return 0; // Block the packet
    }
    log_event("Accepted packet");
    return 1; // Accept the packet
}

int main() {
    int sockfd;
    char buffer[BUFSIZE];
    struct sockaddr_in src_addr;
    socklen_t addr_len;

    // Create raw socket to capture packets
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket to receive all packets
    if (setsockopt(sockfd, IPPROTO_IP, IP_HDRINCL, &(int){1}, sizeof(int)) < 0) {
        perror("Failed to set socket options");
        exit(EXIT_FAILURE);
    }

    log_event("Firewall started, capturing packets...");

    while (1) {
        addr_len = sizeof(src_addr);
        int packet_size = recvfrom(sockfd, buffer, BUFSIZE, 0, (struct sockaddr *)&src_addr, &addr_len);
        
        if (packet_size < 0) {
            perror("Failed to receive packet");
            continue;
        }

        if (!packet_filter(buffer, packet_size)) {
            continue; // Packet is blocked
        }

        // Here, you would normally forward the accepted packets to their destination
        // For this basic example, we simply log it
        log_event("Forwarding a packet (no actual forwarding implemented)");
    }

    close(sockfd);
    return 0;
}