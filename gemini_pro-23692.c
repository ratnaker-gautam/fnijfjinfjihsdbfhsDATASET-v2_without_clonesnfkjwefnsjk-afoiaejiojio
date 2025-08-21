//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: careful
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_BYTES_TO_CAPTURE 2048

/* Ethernet addresses are 6 bytes */
#define ETHER_ADDR_LEN 6

/* Ethernet headers are 14 bytes */
#define SIZE_ETHERNET_HEADER 14

/* IP header */
struct ip_header {
    unsigned char ihl:4; // IP header length
    unsigned char version:4; // IP version
    unsigned char tos; // Type of service
    unsigned short tot_len; // Total length
    unsigned short id; // Identification
    unsigned short frag_off; // Fragment offset
    unsigned char ttl; // Time to live
    unsigned char protocol; // Protocol
    unsigned short checksum; // Header checksum
    unsigned int saddr; // Source address
    unsigned int daddr; // Destination address
};

/* TCP header */
struct tcp_header {
    unsigned short src_port; // Source port
    unsigned short dest_port; // Destination port
    unsigned int seq; // Sequence number
    unsigned int ack; // Acknowledgment number
    unsigned char data_offset:4; // Data offset
    unsigned char reserved:3; // Reserved
    unsigned char flags; // Flags
    unsigned short window; // Window size
    unsigned short checksum; // Header checksum
    unsigned short urgent_ptr; // Urgent pointer
};

/* UDP header */
struct udp_header {
    unsigned short src_port; // Source port
    unsigned short dest_port; // Destination port
    unsigned short len; // Length
    unsigned short checksum; // Header checksum
};

/* ICMP header */
struct icmp_header {
    unsigned char type; // Type
    unsigned char code; // Code
    unsigned short checksum; // Header checksum
    unsigned short id; // Identifier
    unsigned short seq; // Sequence number
};

/* Print out the data in a packet */
void print_packet(unsigned char *data, int size) {
    int i;

    printf("\nPacket size: %d bytes\n", size);

    for (i = 0; i < size; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("%02x ", data[i]);
    }

    printf("\n");
}

/* Print out the headers in a packet */
void print_headers(unsigned char *data, int size) {
    struct ip_header *ip;
    struct tcp_header *tcp;
    struct udp_header *udp;
    struct icmp_header *icmp;

    ip = (struct ip_header *) (data + SIZE_ETHERNET_HEADER);
    printf("IP header:\n");
    printf("\tVersion: %d\n", ip->version);
    printf("\tHeader length: %d bytes\n", ip->ihl * 4);
    printf("\tType of service: %d\n", ip->tos);
    printf("\tTotal length: %d bytes\n", ip->tot_len);
    printf("\tIdentification: %d\n", ip->id);
    printf("\tFragment offset: %d\n", ip->frag_off);
    printf("\tTime to live: %d\n", ip->ttl);
    printf("\tProtocol: %d\n", ip->protocol);
    printf("\tSource address: %s\n", inet_ntoa(*(struct in_addr *) &ip->saddr));
    printf("\tDestination address: %s\n", inet_ntoa(*(struct in_addr *) &ip->daddr));

    if (ip->protocol == 6) {
        tcp = (struct tcp_header *) (data + SIZE_ETHERNET_HEADER + ip->ihl * 4);
        printf("\nTCP header:\n");
        printf("\tSource port: %d\n", ntohs(tcp->src_port));
        printf("\tDestination port: %d\n", ntohs(tcp->dest_port));
        printf("\tSequence number: %u\n", ntohl(tcp->seq));
        printf("\tAcknowledgment number: %u\n", ntohl(tcp->ack));
        printf("\tData offset: %d bytes\n", tcp->data_offset * 4);
        printf("\tFlags: %02x\n", tcp->flags);
        printf("\tWindow size: %d\n", ntohs(tcp->window));
        printf("\tChecksum: %d\n", ntohs(tcp->checksum));
        printf("\tUrgent pointer: %d\n", ntohs(tcp->urgent_ptr));
    } else if (ip->protocol == 17) {
        udp = (struct udp_header *) (data + SIZE_ETHERNET_HEADER + ip->ihl * 4);
        printf("\nUDP header:\n");
        printf("\tSource port: %d\n", ntohs(udp->src_port));
        printf("\tDestination port: %d\n", ntohs(udp->dest_port));
        printf("\tLength: %d bytes\n", ntohs(udp->len));
        printf("\tChecksum: %d\n", ntohs(udp->checksum));
    } else if (ip->protocol == 1) {
        icmp = (struct icmp_header *) (data + SIZE_ETHERNET_HEADER + ip->ihl * 4);
        printf("\nICMP header:\n");
        printf("\tType: %d\n", icmp->type);
        printf("\tCode: %d\n", icmp->code);
        printf("\tChecksum: %d\n", ntohs(icmp->checksum));
        printf("\tIdentifier: %d\n", ntohs(icmp->id));
        printf("\tSequence number: %d\n", ntohs(icmp->seq));
    }
}

/* Callback function for libpcap */
void packet_handler(unsigned char *param, const struct pcap_pkthdr *header, const unsigned char *data) {
    printf("Packet captured at %s\n", ctime((const time_t *) &header->ts.tv_sec));
    print_packet(data, header->caplen);
    print_headers(data, header->caplen);
    printf("\n");
}

int main() {
    pcap_t *handle;
    char *device;
    char error_buffer[PCAP_ERRBUF_SIZE];
    struct bpf_program fp;
    char filter_exp[] = "icmp or udp or tcp";
    bpf_u_int32 mask;
    bpf_u_int32 net;

    /* Get a device to capture packets from */
    device = pcap_lookupdev(error_buffer);
    if (device == NULL) {
        fprintf(stderr, "Error getting device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    /* Get the network mask for the device */
    if (pcap_lookupnet(device, &net, &mask, error_buffer) == -1) {
        fprintf(stderr, "Error getting netmask: %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    /* Open the device for capturing packets */
    handle = pcap_open_live(device, MAX_BYTES_TO_CAPTURE, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    /* Compile the filter expression */
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Set the filter */
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Start capturing packets */
    pcap_loop(handle, -1, packet_handler, NULL);

    /* Cleanup */
    pcap_freecode(&fp);
    pcap_close(handle);

    return EXIT_SUCCESS;
}