//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/ether.h>
#include <arpa/inet.h>
#include <string.h>

#define SNATCH_COUNT 100

void enchanted_packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header = (struct ether_header *) packet;
    struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));

    // Unveiling the ethereal addresses
    printf("A wondrous packet hath been captured:\n");
    printf("Source MAC: %s\n", ether_ntoa((struct ether_addr *)eth_header->ether_shost));
    printf("Destination MAC: %s\n", ether_ntoa((struct ether_addr *)eth_header->ether_dhost));
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

    // Displaying a hint of magic
    printf("Length of the captured spell: %d bytes \n\n", header->len);
}

void launch_the_capture(char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    u_char *filter_program = NULL;
    struct bpf_program compiled_filter;

    // Behold the device splendor
    printf("Culling packets from the wondrous device: %s\n", device);

    // Penned with the aid of the pcap
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", device, errbuf);
        exit(1);
    }

    // Crafting a filter for the ethereal magic
    const char *filter_exp = "ip";
    if (pcap_compile(handle, &compiled_filter, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not compile filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &compiled_filter) == -1) {
        fprintf(stderr, "Could not set filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(1);
    }

    // Summon forth the packet capturing enchantment
    pcap_loop(handle, SNATCH_COUNT, enchanted_packet_handler, filter_program);

    // Clearing away the remnants of the spell
    pcap_freecode(&compiled_filter);
    pcap_close(handle);
    printf("The capturing spell hath concluded its run.\n");
}

int main(int argc, char *argv[]) {
    char *device = NULL;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Seeking the ethereal devices
    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "Could not find device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    printf("Resolved device of mystical might: %s\n", device);
    
    // Embark on the great quest of packet capturing
    launch_the_capture(device);

    return EXIT_SUCCESS;
}