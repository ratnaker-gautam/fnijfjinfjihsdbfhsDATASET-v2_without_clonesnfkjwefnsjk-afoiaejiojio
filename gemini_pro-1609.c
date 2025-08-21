//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: intelligent
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_BYTES_TO_CAPTURE 2048

struct eth_hdr {
    uint8_t dst_mac[6];
    uint8_t src_mac[6];
    uint16_t type;
};

struct ip_hdr {
    uint8_t version_ihl;
    uint8_t tos;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags_fragment_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t header_checksum;
    uint32_t src_ip;
    uint32_t dst_ip;
};

struct tcp_hdr {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint8_t data_offset;
    uint8_t flags;
    uint16_t window_size;
    uint16_t checksum;
    uint16_t urgent_ptr;
};

static char *iface_name = NULL;
static int promisc = 1;
static int timeout = 1000;

static void print_eth_hdr(const uint8_t *data) {
    struct eth_hdr *eth = (struct eth_hdr *)data;
    printf("Ethernet Header:\n");
    printf("  Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        eth->dst_mac[0], eth->dst_mac[1], eth->dst_mac[2],
        eth->dst_mac[3], eth->dst_mac[4], eth->dst_mac[5]);
    printf("  Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        eth->src_mac[0], eth->src_mac[1], eth->src_mac[2],
        eth->src_mac[3], eth->src_mac[4], eth->src_mac[5]);
    printf("  Type: 0x%04x\n", ntohs(eth->type));
}

static void print_ip_hdr(const uint8_t *data) {
    struct ip_hdr *ip = (struct ip_hdr *)data;
    printf("IP Header:\n");
    printf("  Version: %d\n", (ip->version_ihl >> 4));
    printf("  IHL: %d\n", (ip->version_ihl & 0x0f));
    printf("  TOS: 0x%02x\n", ip->tos);
    printf("  Total Length: %d\n", ntohs(ip->total_length));
    printf("  Identification: 0x%04x\n", ntohs(ip->identification));
    printf("  Flags: 0x%04x\n", ntohs(ip->flags_fragment_offset));
    printf("  TTL: %d\n", ip->ttl);
    printf("  Protocol: %d\n", ip->protocol);
    printf("  Header Checksum: 0x%04x\n", ntohs(ip->header_checksum));
    printf("  Source IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->src_ip));
    printf("  Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->dst_ip));
}

static void print_tcp_hdr(const uint8_t *data) {
    struct tcp_hdr *tcp = (struct tcp_hdr *)data;
    printf("TCP Header:\n");
    printf("  Source Port: %d\n", ntohs(tcp->src_port));
    printf("  Destination Port: %d\n", ntohs(tcp->dst_port));
    printf("  Sequence Number: 0x%08x\n", ntohl(tcp->seq_num));
    printf("  Acknowledgment Number: 0x%08x\n", ntohl(tcp->ack_num));
    printf("  Data Offset: %d\n", (tcp->data_offset >> 4));
    printf("  Flags: 0x%02x\n", tcp->flags);
    printf("  Window Size: %d\n", ntohs(tcp->window_size));
    printf("  Checksum: 0x%04x\n", ntohs(tcp->checksum));
    printf("  Urgent Pointer: %d\n", ntohs(tcp->urgent_ptr));
}

static void print_packet(const uint8_t *data, const size_t size) {
    struct eth_hdr *eth = (struct eth_hdr *)data;
    const uint8_t *ip_data = data + sizeof(struct eth_hdr);
    const uint8_t *tcp_data = ip_data + sizeof(struct ip_hdr);

    printf("\nPacket Size: %zu bytes\n", size);
    print_eth_hdr(data);

    switch (ntohs(eth->type)) {
        case 0x0800:
            printf("\nIP Header:\n");
            print_ip_hdr(ip_data);

            switch (ip_data[9]) {
                case 6:
                    printf("\nTCP Header:\n");
                    print_tcp_hdr(tcp_data);
                    break;

                default:
                    printf("Unsupported IP protocol: %d\n", ip_data[9]);
                    break;
            }
            break;

        default:
            printf("Unsupported Ethernet type: 0x%04x\n", ntohs(eth->type));
            break;
    }
}

static void packet_handler(uint8_t *user, const struct pcap_pkthdr *header, const uint8_t *data) {
    print_packet(data, header->caplen);
}

int main(int argc, char **argv) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    iface_name = argv[1];

    handle = pcap_open_live(iface_name, MAX_BYTES_TO_CAPTURE, promisc, timeout, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live(): %s\n", errbuf);
        return EXIT_FAILURE;
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_close(handle);

    return EXIT_SUCCESS;
}