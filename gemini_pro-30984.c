//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: irregular
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// Function to print the captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get the IP addresses of the source and destination
    struct in_addr src_addr, dst_addr;
    memcpy(&src_addr, packet + 12, 4);
    memcpy(&dst_addr, packet + 16, 4);

    // Get the port numbers of the source and destination
    u_int16_t src_port, dst_port;
    memcpy(&src_port, packet + 34, 2);
    memcpy(&dst_port, packet + 36, 2);

    // Get the payload of the packet
    int payload_len = header->len - 40;
    char *payload = malloc(payload_len + 1);
    memcpy(payload, packet + 40, payload_len);
    payload[payload_len] = '\0';

    // Print the packet information
    printf("-------------------------------------------------------------------------------\n");
    printf("**Packet Header**\n");
    printf("Packet length: %d bytes\n", header->len);
    printf("Capture timestamp: %s\n", ctime((const time_t *) &header->ts.tv_sec));
    printf("\n**Source IP Address:** %s\n", inet_ntoa(src_addr));
    printf("**Source Port:** %d\n", ntohs(src_port));
    printf("\n**Destination IP Address:** %s\n", inet_ntoa(dst_addr));
    printf("**Destination Port:** %d\n", ntohs(dst_port));
    printf("\n**Payload:**\n%s\n", payload);
    printf("\n\n");

    // Free the allocated memory
    free(payload);
}

// Function to start the packet capture
void start_capture(char *device) {
    // Open the device for capturing
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, NULL);
    if (handle == NULL) {
        perror("pcap_open_live(): ");
        exit(1);
    }

    // Set the filter expression
    char filter_exp[] = "port 80";
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, filter_exp, 1, 0) != 0) {
        perror("pcap_compile(): ");
        exit(1);
    }
    if (pcap_setfilter(handle, &filter) != 0) {
        perror("pcap_setfilter(): ");
        exit(1);
    }

    // Start the packet capture loop
    int packet_count = 0;
    int num_packets = 10;
    while (packet_count < num_packets) {
        int res = pcap_dispatch(handle, 1, packet_handler, NULL);
        if (res < 0) {
            perror("pcap_dispatch(): ");
            exit(1);
        }
        packet_count++;
    }

    // Close the device
    pcap_close(handle);
}

// Function to list the available network devices
void list_devices() {
    // Get a list of all the available network devices
    pcap_if_t *alldevs;
    if (pcap_findalldevs(&alldevs, NULL) != 0) {
        perror("pcap_findalldevs(): ");
        exit(1);
    }

    // Print the list of network devices
    printf("**Available Network Devices**\n");
    for (pcap_if_t *d = alldevs; d != NULL; d = d->next) {
        printf("Name: %s\n", d->name);
        printf("Description: %s\n", d->description);
        printf("**\n\n");
    }

    // Free the allocated memory
    pcap_freealldevs(alldevs);
}

// Main function
int main(int argc, char **argv) {
    // Parse the command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(1);
    }

    // Start the packet capture
    start_capture(argv[1]);

    // List the available network devices
    //list_devices();

    return 0;
}