//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>

#define PORT 8080
#define BUF_SIZE 8192

// Function to compute the checksum for an IP header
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

// Function to create a raw socket
int create_raw_socket() {
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to set up the sockaddr_in structure
void setup_sockaddr(struct sockaddr_in *addr, char *ip_address) {
    memset(addr, 0, sizeof(struct sockaddr_in));
    addr->sin_family = AF_INET;
    addr->sin_port = htons(PORT);
    addr->sin_addr.s_addr = inet_addr(ip_address);
}

// Function to create an IP header
struct iphdr *create_ip_header(struct iphdr *ip_hdr, char *src_ip, char *dest_ip) {
    ip_hdr->version = 4;
    ip_hdr->ihl = 5;
    ip_hdr->tos = 0;
    ip_hdr->tot_len = sizeof(struct iphdr);
    ip_hdr->id = htonl(54321);
    ip_hdr->frag_off = 0;
    ip_hdr->ttl = 64;
    ip_hdr->protocol = IPPROTO_TCP;
    ip_hdr->check = 0; // Initial checksum
    ip_hdr->saddr = inet_addr(src_ip);
    ip_hdr->daddr = inet_addr(dest_ip);
    
    // Calculate checksum
    ip_hdr->check = checksum((unsigned short *)ip_hdr, sizeof(struct iphdr));
    
    return ip_hdr;
}

// Function to create a TCP segment
void create_tcp_segment(char *buffer, int *ip_len) {
    struct iphdr *ip_hdr = (struct iphdr *)buffer;
    ip_hdr = create_ip_header(ip_hdr, "192.168.1.1", "192.168.1.100"); // Sample IPs

    *ip_len = sizeof(struct iphdr);
}

// Function to log blocked packets
void log_blocked_packet(struct iphdr *ip_hdr) {
    FILE *log_file = fopen("blocked_packets.log", "a");
    if (log_file) {
        fprintf(log_file, "Blocked packet from %s to %s\n", 
                inet_ntoa(*(struct in_addr *)&ip_hdr->saddr),
                inet_ntoa(*(struct in_addr *)&ip_hdr->daddr));
        fclose(log_file);
    }
}

// Main function
int main() {
    int sock = create_raw_socket();
    char buffer[BUF_SIZE];
    struct sockaddr_in addr;
    int addr_len = sizeof(addr);

    printf("Starting Firewall...\n");

    while (1) {
        int bytes_received = recvfrom(sock, buffer, BUF_SIZE, 0, (struct sockaddr *)&addr, (socklen_t *)&addr_len);
        if (bytes_received < 0) {
            perror("Failed to receive data");
            continue;
        }

        struct iphdr *ip_hdr = (struct iphdr *)buffer;
        unsigned short protocol = ip_hdr->protocol;

        // Basic filtering logic: block UDP packets
        if (protocol == IPPROTO_UDP) {
            printf("Blocked UDP packet from %s to %s\n", 
                   inet_ntoa(*(struct in_addr *)&ip_hdr->saddr),
                   inet_ntoa(*(struct in_addr *)&ip_hdr->daddr));
            log_blocked_packet(ip_hdr);
            continue; // Drop the packet
        }

        printf("Received packet from %s to %s.\n", 
               inet_ntoa(*(struct in_addr *)&ip_hdr->saddr),
               inet_ntoa(*(struct in_addr *)&ip_hdr->daddr));
        
        // Other packet processing logic could go here
        
        // Simulate processing delay
        sleep(1);
    }

    close(sock);
    return 0;
}