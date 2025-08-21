//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Romeo and Juliet
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

// As we capture the packets, let us narrate their tale:
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));

    // Begin the gentle expression of variables:
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    // Showing the origin and destination:
    inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    // Let our hearts unveil the beauty within:
    printf("Oh doth the packets float through the air!\n");
    printf("A noble source, from %s dost the journey begin,\n", source_ip);
    printf("To the fair destination, %s, sweetly they bear.\n", dest_ip);
    
    // Gently we sing, the vivid TCP tale:
    printf("Through ports they dare to dance, %d to %d,\n", ntohs(tcp_header->source), ntohs(tcp_header->dest));
    printf("The rhythm of data, in harmony, they tread.\n");
    
    // A moment's pause to breathe in the grace:
    printf("Alas, the length of this packet, %d shall reveal,\n", header->len);
    printf("A fleeting glance at a story concealed.\n");
    printf("---------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    // Ah! A plea to the heavens, for a capture device:
    char *dev;           // Device name
    char errbuf[PCAP_ERRBUF_SIZE]; // For error messages
    pcap_t *handle;     // Handle for pcap

    // The heart doth long for the first device it can find:
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Alas, could not find a capture device: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    
    // Our capture shall begin on the chosen path:
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Oh cruel fate, could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // With hearts united, we shall start to capture:
    printf("Oh joy! We now dance with the packets of the night...\n");
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // At the end of the night, we must bid farewell:
    pcap_close(handle);
    printf("With a heavy heart, we part from this dance, until another day...\n");
    return EXIT_SUCCESS;
}