//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Claude Shannon
#include <pcap.h>
#include <stdio.h>

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    printf("Packet captured!\n");
    printf("Length: %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++)
    {
        printf("%02X ", packet[i]);
    }
    printf("\n\n");
}

int main()
{
    char *device;
    char *filter;
    int snaplen;
    int promisc;
    int timeout;

    device = pcap_lookupdev(NULL);
    if (device == NULL)
    {
        fprintf(stderr, "No suitable device found!\n");
        return -1;
    }

    filter = "tcp";
    snaplen = 65535;
    promisc = 1;
    timeout = 1000;

    pcap_t *handle = pcap_open_live(device, snaplen, promisc, timeout, NULL);
    if (handle == NULL)
    {
        fprintf(stderr, "Could not open device %s!\n", device);
        return -1;
    }

    if (pcap_compile(handle, &filter, 1, 0, NULL) == -1)
    {
        fprintf(stderr, "Could not compile filter %s!\n", filter);
        return -1;
    }

    if (pcap_setfilter(handle, &filter) == -1)
    {
        fprintf(stderr, "Could not set filter %s!\n", filter);
        return -1;
    }

    pcap_loop(handle, -1, got_packet, NULL);

    pcap_close(handle);

    return 0;
}