//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>
#include <time.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skipping Ethernet header

    // Get IP address
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    // Timestamp
    time_t ms_epoch = header->ts.tv_sec;
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&ms_epoch));
    sprintf(timestamp + strlen(timestamp), ".%03ld", header->ts.tv_usec / 1000);

    // Packet information
    printf(" 🕒 %s : Captured Packet  \n", timestamp);
    printf(" 🌍 Source IP: %s  → Destination IP: %s  \n", source_ip, dest_ip);

    // Protocol
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf(" ⚙ Protocol: TCP  \n");
            break;
        case IPPROTO_UDP:
            printf(" ⚙ Protocol: UDP  \n");
            break;
        default:
            printf(" ⚙ Protocol: Other (not TCP/UDP)  \n");
            break;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf(" 💡 Usage: %s <network_device>  \n", argv[0]);
        return 1;
    }

    char *device = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the device for packet capturing
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, " 🚫 Couldn't open device %s: %s  \n", device, errbuf);
        return 1;
    }

    // Print capturing details
    printf(" 🎉 Capturing packets on device: %s  \n", device);
    
    // Start packet capturing
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_close(handle);
    return 0;
}