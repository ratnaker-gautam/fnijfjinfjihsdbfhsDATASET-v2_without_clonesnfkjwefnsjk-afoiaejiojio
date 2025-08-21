//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_PACKETS 1000

void got_packet(u_char *args, const struct pcap_pkthdr *header,
                  const u_char *packet)
{
    printf("I got a packet! It's %d bytes long.\n", header->len);
    printf("The source IP address is %s\n", inet_ntoa(*(struct in_addr *)packet));
    printf("The destination IP address is %s\n", inet_ntoa(*(struct in_addr *)(packet + 16)));
    printf("The protocol is %d\n", *(packet + 23));
    printf("The payload is:\n");
    for (int i = 54; i < header->len; i++)
    {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

int main()
{
    pcap_t *handle;
    char *device;
    bpf_u_int32 net, mask;
    struct bpf_program fp;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the network device for sniffing
    device = pcap_lookupdev(errbuf);
    if (device == NULL)
    {
        fprintf(stderr, "Couldn't find a network device: %s\n", errbuf);
        return 1;
    }

    // Get the network address and mask
    if (pcap_lookupnet(device, &net, &mask, errbuf) == -1)
    {
        fprintf(stderr, "Couldn't get the network address and mask: %s\n", errbuf);
        return 1;
    }

    // Open the network device
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL)
    {
        fprintf(stderr, "Couldn't open the network device: %s\n", errbuf);
        return 1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, "port 80", 0, net) == -1)
    {
        fprintf(stderr, "Couldn't compile the filter expression: %s\n", pcap_geterr(handle));
        return 1;
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1)
    {
        fprintf(stderr, "Couldn't set the filter: %s\n", pcap_geterr(handle));
        return 1;
    }

    // Start sniffing
    pcap_loop(handle, MAX_PACKETS, got_packet, NULL);

    // Close the network device
    pcap_close(handle);

    return 0;
}