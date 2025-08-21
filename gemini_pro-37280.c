//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <time.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void packet_handler(u_char *arg, const struct pcap_pkthdr *header, const u_char *packet)
{
    struct tm *ltime;
    char timestr[32];
    int i, psize;

    psize = header->len;
    ltime = localtime(&header->ts.tv_sec);
    strftime(timestr, sizeof timestr, "%Y-%m-%d %H:%M:%S", ltime);

    printf("%s.%06d ", timestr, header->ts.tv_usec);
    printf("len=%d\n", psize);

    for (i = 0; i < psize; i++)
    {
        if ((i % 16) == 0)
        {
            printf("\n");
        }
        printf(" %02x", packet[i]);
    }
    printf("\n\n");
}

int main(int argc, char **argv)
{
    char *device, *filter_exp;
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    bpf_u_int32 net, mask;

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s device filter_expression\n", argv[0]);
        return -1;
    }
    device = argv[1];
    filter_exp = argv[2];

    if (pcap_lookupnet(device, &net, &mask, error_buffer) == -1)
    {
        fprintf(stderr, "pcap_lookupnet(): %s\n", error_buffer);
        return -1;
    }

    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL)
    {
        fprintf(stderr, "pcap_open_live(): %s\n", error_buffer);
        return -1;
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1)
    {
        fprintf(stderr, "pcap_compile(): %s\n", pcap_geterr(handle));
        return -1;
    }

    if (pcap_setfilter(handle, &fp) == -1)
    {
        fprintf(stderr, "pcap_setfilter(): %s\n", pcap_geterr(handle));
        return -1;
    }

    pcap_loop(handle, -1, packet_handler, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}