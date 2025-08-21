//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: genious
#include <pcap.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SNAP_LEN 1518

void print_eth_header(const u_char *packet) {
    printf("Ethernet Header:\n");
    printf("\tDestination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", packet[0], packet[1], packet[2], packet[3], packet[4], packet[5]);
    printf("\tSource MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", packet[6], packet[7], packet[8], packet[9], packet[10], packet[11]);
    printf("\tEtherType: %04x\n", ntohs(*(uint16_t *)(packet + 12)));
}

void print_ip_header(const u_char *packet) {
    printf("IP Header:\n");
    printf("\tVersion: %d\n", packet[14] >> 4);
    printf("\tHeader Length: %d bytes\n", (packet[14] & 0x0F) * 4);
    printf("\tType of Service: %d\n", packet[15]);
    printf("\tTotal Length: %d bytes\n", ntohs(*(uint16_t *)(packet + 16)));
    printf("\tIdentification: %d\n", ntohs(*(uint16_t *)(packet + 18)));
    printf("\tFlags: %d\n", packet[21] >> 5);
    printf("\tFragment Offset: %d bytes\n", ntohs(*(uint16_t *)(packet + 20)) & 0x1FFF);
    printf("\tTime to Live: %d\n", packet[22]);
    printf("\tProtocol: %d\n", packet[23]);
    printf("\tHeader Checksum: %04x\n", ntohs(*(uint16_t *)(packet + 24)));
    printf("\tSource IP: %d.%d.%d.%d\n", packet[26], packet[27], packet[28], packet[29]);
    printf("\tDestination IP: %d.%d.%d.%d\n", packet[30], packet[31], packet[32], packet[33]);
}

void print_tcp_header(const u_char *packet) {
    printf("TCP Header:\n");
    printf("\tSource Port: %d\n", ntohs(*(uint16_t *)(packet + 34)));
    printf("\tDestination Port: %d\n", ntohs(*(uint16_t *)(packet + 36)));
    printf("\tSequence Number: %u\n", ntohl(*(uint32_t *)(packet + 38)));
    printf("\tAcknowledgement Number: %u\n", ntohl(*(uint32_t *)(packet + 42)));
    printf("\tHeader Length: %d bytes\n", (packet[46] >> 4) * 4);
    printf("\tFlags: %d\n", packet[47]);
    printf("\tWindow Size: %d bytes\n", ntohs(*(uint16_t *)(packet + 48)));
    printf("\tChecksum: %04x\n", ntohs(*(uint16_t *)(packet + 50)));
    printf("\tUrgent Pointer: %d\n", ntohs(*(uint16_t *)(packet + 52)));
}

void print_udp_header(const u_char *packet) {
    printf("UDP Header:\n");
    printf("\tSource Port: %d\n", ntohs(*(uint16_t *)(packet + 34)));
    printf("\tDestination Port: %d\n", ntohs(*(uint16_t *)(packet + 36)));
    printf("\tLength: %d bytes\n", ntohs(*(uint16_t *)(packet + 38)));
    printf("\tChecksum: %04x\n", ntohs(*(uint16_t *)(packet + 40)));
}

void handle_packet(u_char *arg, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Captured at %s\n", ctime((const time_t *)&header->ts.tv_sec));
    printf("Packet Length: %d bytes\n", header->len);

    print_eth_header(packet);

    switch (ntohs(*(uint16_t *)(packet + 12))) {
        case 0x0800:
            print_ip_header(packet);

            switch (packet[23]) {
                case 6:
                    print_tcp_header(packet);
                    break;
                case 17:
                    print_udp_header(packet);
                    break;
                default:
                    printf("Unsupported protocol\n");
                    break;
            }
            break;
        default:
            printf("Unsupported EtherType\n");
            break;
    }

    printf("\n");
}

int main() {
    char *device;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "Error finding a network device: %s\n", errbuf);
        return 1;
    }

    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening the network device: %s\n", errbuf);
        return 1;
    }

    pcap_loop(handle, -1, handle_packet, NULL);

    pcap_close(handle);

    return 0;
}