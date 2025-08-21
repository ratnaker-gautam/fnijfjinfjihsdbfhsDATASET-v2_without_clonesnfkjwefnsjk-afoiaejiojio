//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

/* Callback function for libpcap */
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    printf("Got a packet!\n");
    printf("Packet length: %d\n", header->len);
    printf("Packet data:\n");

    /* Print the first 256 bytes of the packet */
    for (int i = 0; i < 256 && i < header->len; i++)
    {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

int main()
{
    /* Get the default device for packet capture */
    char *dev = pcap_lookupdev(NULL);
    if (dev == NULL)
    {
        fprintf(stderr, "Could not find default device for packet capture\n");
        exit(EXIT_FAILURE);
    }

    /* Open the device for packet capture */
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 100, NULL);
    if (handle == NULL)
    {
        fprintf(stderr, "Could not open device for packet capture\n");
        exit(EXIT_FAILURE);
    }

    /* Set the filter for the packet capture */
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp", 1, 0) < 0)
    {
        fprintf(stderr, "Could not compile filter for packet capture\n");
        exit(EXIT_FAILURE);
    }
    if (pcap_setfilter(handle, &filter) < 0)
    {
        fprintf(stderr, "Could not set filter for packet capture\n");
        exit(EXIT_FAILURE);
    }

    /* Start the packet capture loop */
    pcap_loop(handle, -1, packet_handler, NULL);

    /* Close the device for packet capture */
    pcap_close(handle);

    return EXIT_SUCCESS;
}