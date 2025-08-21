//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: relaxed
#include <stdio.h>
#include <pcap.h>

// Function to display packet data
void display_packet(u_char *data, int len) {
    int i;
    for (i = 0; i < len; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

// Function to handle captured packets
void process_packet(u_char *data, struct pcap_pkthdr *header, void *userdata) {
    display_packet(data, header->len);
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[] = "tcp port 80";
    struct bpf_program filter;

    // Open a capture session
    handle = pcap_open_live("eth0", 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live(): %s\n", errbuf);
        return 1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, filter_str, 0, 0)!= 0) {
        fprintf(stderr, "pcap_compile(): %s\n", pcap_geterr(handle));
        return 1;
    }

    // Set the filter for the capture session
    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "pcap_setfilter(): %s\n", pcap_geterr(handle));
        return 1;
    }

    // Loop to capture packets
    while (pcap_dispatch(handle, -1, process_packet, NULL)!= -1) {
        // Do nothing
    }

    // Close the capture session
    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}