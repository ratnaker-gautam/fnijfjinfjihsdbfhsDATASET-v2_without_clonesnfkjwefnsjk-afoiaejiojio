//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: complete
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Callback function that is called for every packet captured.
 *
 * @param user Pointer to user data.
 * @param header Pointer to the packet header.
 * @param packet Pointer to the packet data.
 */
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet)
{
    // Print the packet length
    printf("Packet length: %d\n", header->len);

    // Print the timestamp
    printf("Timestamp: %ld.%06d\n", header->ts.tv_sec, header->ts.tv_usec);

    // Print the packet data
    printf("Packet data:");
    for (int i = 0; i < header->len; i++)
    {
        printf(" %02x", packet[i]);
    }
    printf("\n\n");
}

int main(int argc, char **argv)
{
    // Check if the user specified an interface to capture from.
    if (argc != 2)
    {
        printf("Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the network interface for capturing.
    pcap_t *handle = pcap_open_live(argv[1], 65535, 1, 1000, NULL);
    if (handle == NULL)
    {
        printf("Error opening interface %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Set the filter expression.
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp", 1, 0) != 0)
    {
        printf("Error compiling filter\n");
        pcap_close(handle);
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) != 0)
    {
        printf("Error setting filter\n");
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    // Start capturing packets.
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface.
    pcap_close(handle);

    return EXIT_SUCCESS;
}