//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: portable
#include <stdio.h>
#include <pcap.h>

// Function to print the packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet size: %d\n", header->len);
    printf("Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

// Function to handle packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet(args, header, packet);
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    bpf_u_int32 net, mask;
    char filter_str[100];

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stdout, "Error opening the device: %s\n", errbuf);
        return 1;
    }

    // Compile the filter expression
    sprintf(filter_str, "tcp port 80");
    if (pcap_compile(handle, &net, filter_str, 1, mask) == -1) {
        fprintf(stdout, "Error compiling the filter expression: %s\n", pcap_geterr(handle));
        return 2;
    }

    // Set the filter
    if (pcap_setfilter(handle, &net) == -1) {
        fprintf(stdout, "Error setting the filter: %s\n", pcap_geterr(handle));
        return 3;
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the device
    pcap_close(handle);

    return 0;
}