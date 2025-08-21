//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Cryptic
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PACKET_SIZE 65535

struct ether_header {
    uint8_t dest[6];
    uint8_t src[6];
    uint16_t type;
};

struct ip_header {
    uint8_t version;
    uint8_t header_length;
    uint8_t tos;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    uint32_t source_ip;
    uint32_t destination_ip;
};

struct tcp_header {
    uint16_t source_port;
    uint16_t destination_port;
    uint32_t sequence_number;
    uint32_t acknowledgement_number;
    uint8_t data_offset;
    uint8_t flags;
    uint16_t window_size;
    uint16_t checksum;
    uint16_t urgent_pointer;
};

struct udp_header {
    uint16_t source_port;
    uint16_t destination_port;
    uint16_t length;
    uint16_t checksum;
};

void print_ethernet_header(struct ether_header *header) {
    printf("Ethernet header:\n");
    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        header->dest[0], header->dest[1], header->dest[2],
        header->dest[3], header->dest[4], header->dest[5]);
    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        header->src[0], header->src[1], header->src[2],
        header->src[3], header->src[4], header->src[5]);
    printf("Type: %04x\n", header->type);
}

void print_ip_header(struct ip_header *header) {
    printf("IP header:\n");
    printf("Version: %d\n", header->version);
    printf("Header length: %d bytes\n", header->header_length * 4);
    printf("Type of service: %d\n", header->tos);
    printf("Total length: %d bytes\n", header->total_length);
    printf("Identification: %d\n", header->identification);
    printf("Flags: %d\n", header->flags);
    printf("Time to live: %d\n", header->ttl);
    printf("Protocol: %d\n", header->protocol);
    printf("Checksum: %d\n", header->checksum);
    printf("Source IP: %d.%d.%d.%d\n",
        (header->source_ip >> 24) & 0xff,
        (header->source_ip >> 16) & 0xff,
        (header->source_ip >> 8) & 0xff,
        header->source_ip & 0xff);
    printf("Destination IP: %d.%d.%d.%d\n",
        (header->destination_ip >> 24) & 0xff,
        (header->destination_ip >> 16) & 0xff,
        (header->destination_ip >> 8) & 0xff,
        header->destination_ip & 0xff);
}

void print_tcp_header(struct tcp_header *header) {
    printf("TCP header:\n");
    printf("Source port: %d\n", header->source_port);
    printf("Destination port: %d\n", header->destination_port);
    printf("Sequence number: %d\n", header->sequence_number);
    printf("Acknowledgement number: %d\n", header->acknowledgement_number);
    printf("Data offset: %d bytes\n", header->data_offset * 4);
    printf("Flags: %d\n", header->flags);
    printf("Window size: %d bytes\n", header->window_size);
    printf("Checksum: %d\n", header->checksum);
    printf("Urgent pointer: %d bytes\n", header->urgent_pointer);
}

void print_udp_header(struct udp_header *header) {
    printf("UDP header:\n");
    printf("Source port: %d\n", header->source_port);
    printf("Destination port: %d\n", header->destination_port);
    printf("Length: %d bytes\n", header->length);
    printf("Checksum: %d\n", header->checksum);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *ethernet_header;
    struct ip_header *ip_header;
    struct tcp_header *tcp_header;
    struct udp_header *udp_header;

    ethernet_header = (struct ether_header *)packet;
    printf("Packet length: %d bytes\n", header->len);
    print_ethernet_header(ethernet_header);

    if (ethernet_header->type == 0x0800) {
        ip_header = (struct ip_header *)(packet + sizeof(struct ether_header));
        printf("IP header:\n");
        print_ip_header(ip_header);

        if (ip_header->protocol == 6) {
            tcp_header = (struct tcp_header *)(packet + sizeof(struct ether_header) + sizeof(struct ip_header));
            printf("TCP header:\n");
            print_tcp_header(tcp_header);
        } else if (ip_header->protocol == 17) {
            udp_header = (struct udp_header *)(packet + sizeof(struct ether_header) + sizeof(struct ip_header));
            printf("UDP header:\n");
            print_udp_header(udp_header);
        }
    }

    printf("\n");
}

int main(int argc, char **argv) {
    char *device;
    pcap_t *handle;
    struct bpf_program filter;
    char filter_string[] = "port 80";
    bpf_u_int32 netmask;
    bpf_u_int32 ip;

    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return -1;
    }

    device = argv[1];

    if (pcap_lookupnet(device, &ip, &netmask, NULL) == -1) {
        printf("Couldn't get netmask for device %s\n", device);
        return -1;
    }

    handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, NULL);
    if (handle == NULL) {
        printf("Couldn't open device %s\n", device);
        return -1;
    }

    if (pcap_compile(handle, &filter, filter_string, 1, netmask) == -1) {
        printf("Couldn't compile filter %s\n", filter_string);
        return -1;
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Couldn't set filter %s\n", filter_string);
        return -1;
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_close(handle);

    return 0;
}