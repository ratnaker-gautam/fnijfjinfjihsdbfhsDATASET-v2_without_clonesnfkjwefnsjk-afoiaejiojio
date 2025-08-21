//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

void print_payload(const u_char *payload, int len) {
    printf("Payload (%d bytes):\n", len);
    for (int i = 0; i < len; i++) {
        printf("%02X ", payload[i]);
    }
    printf("\n");
}

void handle_packet(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    int ip_header_len, tcp_header_len;
    char source_ip[INET_ADDRSTRLEN], destination_ip[INET_ADDRSTRLEN];

    // Extract the IP header
    ip_header = (struct ip *) (packet + 14);  // 14 bytes for Ethernet header
    ip_header_len = ip_header->ip_hl * 4;  // Length of IP header in bytes

    // Convert IP addresses from binary to string
    inet_ntop(AF_INET, &(ip_header->ip_src.s_addr), source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst.s_addr), destination_ip, INET_ADDRSTRLEN);

    // Extract the TCP header
    tcp_header = (struct tcphdr *) (packet + 14 + ip_header_len);  // 14 bytes for Ethernet header, ip_header_len for IP header
    tcp_header_len = tcp_header->th_off * 4;  // Length of TCP header in bytes

    printf("Packet received:\n");
    printf("Source IP: %s\n", source_ip);
    printf("Destination IP: %s\n", destination_ip);
    printf("Source port: %d\n", ntohs(tcp_header->th_sport));
    printf("Destination port: %d\n", ntohs(tcp_header->th_dport));
    printf("Sequence number: %u\n", ntohl(tcp_header->th_seq));
    printf("Acknowledgement number: %u\n", ntohl(tcp_header->th_ack));
    printf("TCP flags:\n");
    if (tcp_header->th_flags & TH_FIN) printf("FIN ");
    if (tcp_header->th_flags & TH_SYN) printf("SYN ");
    if (tcp_header->th_flags & TH_RST) printf("RST ");
    if (tcp_header->th_flags & TH_PUSH) printf("PUSH ");
    if (tcp_header->th_flags & TH_ACK) printf("ACK ");
    if (tcp_header->th_flags & TH_URG) printf("URG ");
    printf("\n");

    // Print the payload if there is any
    int payload_len = header->caplen - 14 - ip_header_len - tcp_header_len;
    if (payload_len > 0) {
        print_payload(packet + 14 + ip_header_len + tcp_header_len, payload_len);
    }

    printf("\n");
}

int main() {
    char *device;
    pcap_t *handle;
    struct bpf_program filter;
    bpf_u_int32 netmask;

    // Get the default network device
    device = pcap_lookupdev(NULL);
    if (device == NULL) {
        perror("pcap_lookupdev()");
        return -1;
    }

    // Open the network device for packet capture
    handle = pcap_open_live(device, BUFSIZ, 1, 100, NULL);
    if (handle == NULL) {
        perror("pcap_open_live()");
        return -1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, "port 80", 0, netmask) == -1) {
        perror("pcap_compile()");
        return -1;
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        perror("pcap_setfilter()");
        return -1;
    }

    // Start capturing packets
    pcap_loop(handle, -1, handle_packet, NULL);

    // Close the network device
    pcap_close(handle);

    return 0;
}