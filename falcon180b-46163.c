//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: calm
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SNAPLEN 65535
#define MAX_PKTS 100

pcap_t *handle;
char *dev = "eth0";
char errbuf[PCAP_ERRBUF_SIZE];

void packet_handler(u_char *usrdata, const struct pcap_pkthdr *h, const u_char *sp)
{
    int i;
    char *packet = (char *)malloc(h->caplen);
    memcpy(packet, sp, h->caplen);
    printf("Packet %d:\n", h->caplen);
    for (i = 0; i < h->caplen; i++)
    {
        if (isprint(packet[i]))
            printf("%c", packet[i]);
        else
            printf(".");
    }
    printf("\n");
    free(packet);
}

int main()
{
    char filter_exp[] = "tcp port 80";
    struct bpf_program fp;
    int optimize = 1;
    int netmask = 0xffffff00;
    int ret = 0;

    handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 1000, errbuf);

    if (handle == NULL)
    {
        printf("Error while opening live capture device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_exp, optimize, netmask)!= 0)
    {
        printf("Error while compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0)
    {
        printf("Error while setting filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (1)
    {
        ret = pcap_dispatch(handle, MAX_PKTS, packet_handler, NULL);
        if (ret == -1)
        {
            printf("Error while dispatching packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
        else if (ret == 0)
        {
            printf("No packets received\n");
        }
    }

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}