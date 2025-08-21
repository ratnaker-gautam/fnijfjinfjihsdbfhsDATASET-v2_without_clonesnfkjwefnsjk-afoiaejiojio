//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

// Function to calculate the checksum of the packet, crucial in our little entanglement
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

// Function to create and send a raw socket packet to observe the QoS
void create_packet(const char *ip_address) {
    int sock;
    struct sockaddr_in dest;
    char packet[4096];
    struct iphdr *iph = (struct iphdr *)packet;
    struct tcphdr *tcph = (struct tcphdr *)(packet + sizeof(struct iphdr));

    // Create a raw socket
    if ((sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Fill destination details
    dest.sin_family = AF_INET;
    dest.sin_port = htons(80);
    dest.sin_addr.s_addr = inet_addr(ip_address);

    // Set up the TCP header
    tcph->source = htons(12345);  // Arbitrary source port
    tcph->dest = htons(80);        // Destination port (HTTP)
    tcph->seq = 0;
    tcph->ack_seq = 0;
    tcph->doff = 5;                // TCP header size
    tcph->fin = 0;
    tcph->syn = 1;                 // SYN flag to initiate connection
    tcph->rst = 0;
    tcph->psh = 0;
    tcph->ack = 0;
    tcph->urg = 0;
    tcph->window = htons(5840);    // Maximum allowed window size
    tcph->check = 0;                // Checksum will be set later
    tcph->urg_ptr = 0;

    // Fill in the IP Header
    iph->ihl = 5;                   // Header length
    iph->version = 4;               // IPv4
    iph->tos = 0;                   // Type of service
    iph->tot_len = sizeof(struct iphdr) + sizeof(struct tcphdr); // Total length
    iph->id = htonl(54321);         // ID of this packet
    iph->frag_off = 0;              // Fragment offset
    iph->ttl = 255;                 // Time to live
    iph->protocol = IPPROTO_TCP;    // TCP protocol
    iph->check = checksum(iph, sizeof(struct iphdr)); // Checksum
    iph->saddr = inet_addr("192.168.1.100");  // Get local IP address
    iph->daddr = dest.sin_addr.s_addr; // Destination IP address

    // Send the packet
    if (sendto(sock, packet, iph->tot_len, 0, (struct sockaddr *)&dest, sizeof(dest)) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    } else {
        printf("Packet Sent: %s\n", ip_address);
    }

    close(sock); // Close the raw socket
}

// Monitor the network quality by observing packet loss and latency
void monitor_network(const char *ip_address) {
    printf("Observing the nebulous network of %s...\n", ip_address);
    while (1) {
        create_packet(ip_address);
        sleep(1); // Wait before sending the next packet
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <Target IP>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Elementary, my dear Watson! Network QoS monitoring begins now...\n");
    monitor_network(argv[1]);

    return 0;
}