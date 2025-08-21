//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

// Callback function for packet handling
void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ipHeader = (struct ip*)(packet + 14); // IP header follows Ethernet header
    struct tcphdr *tcpHeader = (struct tcphdr*)(packet + 14 + (ipHeader->ip_hl * 4)); // TCP header follows IP header
    
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    
    inet_ntop(AF_INET, &ipHeader->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ipHeader->ip_dst, dst_ip, sizeof(dst_ip));
    
    printf("Source IP: %s:%d\tDestination IP: %s:%d\n",
           src_ip, ntohs(tcpHeader->source), dst_ip, ntohs(tcpHeader->dest));
}

void startPacketCapture(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    
    // Open the device for packet capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    // Set a filter for TCP packets only
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, "tcp", 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not compile filter: %s\n", pcap_geterr(handle));
        return;
    }
    
    // Set the compiled filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not set filter: %s\n", pcap_geterr(handle));
        return;
    }
    
    // Start capturing packets
    pcap_loop(handle, 0, packetHandler, NULL);
    
    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_device>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    printf("Starting packet capture on device: %s\n", argv[1]);
    
    startPacketCapture(argv[1]);
    return EXIT_SUCCESS;
}