//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_FILTER_LENGTH 100
#define MAX_PACKETS 65536

// Function prototypes
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void set_filter(pcap_t *handle, const char *filter_exp);
void capture_packets(const char *device, const char *filter_exp, int packet_count);

int main(int argc, char **argv) {
    char *device; // Network device to capture packets
    char error_buffer[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    char filter_exp[MAX_FILTER_LENGTH]; // Packet filter expression
    int packet_count = MAX_PACKETS; // Number of packets to capture

    // Get the default device for capturing
    device = pcap_lookupdev(error_buffer);
    if (device == NULL) {
        fprintf(stderr, "Couldn't find a device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }
    
    printf("Using device: %s\n", device);
    
    // Get the filter expression from the user
    printf("Enter filter (e.g. 'tcp', 'udp', 'icmp'): ");
    fgets(filter_exp, MAX_FILTER_LENGTH, stdin);
    filter_exp[strcspn(filter_exp, "\n")] = 0; // Remove newline character

    // Capture packets
    capture_packets(device, filter_exp, packet_count);

    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Print the packet header information
    printf("Packet length: [%d] \n", header->len);
    
    // Print the first 16 bytes of the packet data in hexadecimal format
    printf("Data: ");
    for(int i = 0; i < 16 && i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

void set_filter(pcap_t *handle, const char *filter_exp) {
    struct bpf_program fp; // Compiled filter
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }
    pcap_freecode(&fp); // Free memory allocated to the filter
}

void capture_packets(const char *device, const char *filter_exp, int packet_count) {
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for packet capture
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, error_buffer);
        exit(EXIT_FAILURE);
    }

    // Set the filter for the capture session
    set_filter(handle, filter_exp);

    // Start capturing packets
    printf("Starting packet capture...\n");
    pcap_loop(handle, packet_count, packet_handler, NULL);

    // Close the capture handle
    pcap_close(handle);
    printf("Packet capture finished.\n");
}