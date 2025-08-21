//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: all-encompassing
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

// An improved version of the packet dump program
// It will capture packets from a certain interface and dump them to a file.

// Define the maximum size of a packet
#define MAX_PACKET_SIZE 65535

// Define the callback function that will be called for each packet received
void packet_handler(u_char *param, const struct pcap_pkthdr *header, const u_char *pkt_data)
{
    // Print the timestamp of the packet
    printf("Timestamp: %d.%06d\n", header->ts.tv_sec, header->ts.tv_usec);

    // Print the length of the packet
    printf("Length: %d\n", header->len);

    // Print the packet data
    for (int i = 0; i < header->len; i++)
    {
        printf("%02x ", pkt_data[i]);
    }

    printf("\n\n");
}

int main(int argc, char *argv[])
{
    // Check if the user has provided an interface to capture packets from
    if (argc < 2)
    {
        printf("Usage: %s <interface>\n", argv[0]);
        return -1;
    }

    // Initialize the pcap library
    pcap_t *handle = pcap_open_live(argv[1], MAX_PACKET_SIZE, 1, 1000, NULL);
    if (handle == NULL)
    {
        printf("Error initializing pcap library: %s\n", pcap_geterr(handle));
        return -1;
    }

    // Set the filter to capture all packets
    bpf_u_int32 netmask;
    if (pcap_lookupnet(argv[1], &netmask, &netmask, NULL) == -1)
    {
        printf("Error getting netmask: %s\n", pcap_geterr(handle));
        return -1;
    }

    struct bpf_program bpf;
    if (pcap_compile(handle, &bpf, "ip", 1, netmask) == -1)
    {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    if (pcap_setfilter(handle, &bpf) == -1)
    {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);

    return 0;
}