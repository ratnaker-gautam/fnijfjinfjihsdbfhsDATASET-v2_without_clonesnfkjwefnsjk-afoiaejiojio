//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ken Thompson
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <signal.h>
#define __attribute__(x)

static pcap_t *p;
static void sig_handler(int sig)
{
    exit(0);
}

void recvall(u_char *user, const struct pcap_pkthdr *h, const u_char *bytes)
{
    static int i = 0;
    printf("Packet %d: %d bytes\n", ++i, h->len);
    dump(bytes, h->len);
}

void dump(const u_char *data, int len)
{
    int i, j;
    for (i = 0; i < len; i++) {
        if (i % 16 == 0)
            printf("%04x ", i);
        printf("%02x ", data[i]);
        if ((i + 1) % 8 == 0)
            printf("- ");
        if ((i + 1) % 16 == 0)
            printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    char errbuf[PCAP_ERRBUF_SIZE];
    char *device = NULL;
    bpf_u_int32 net, mask;

    signal(SIGINT, sig_handler);
    if (argc > 1)
        device = argv[1];
    if (pcap_lookupnet(device, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "pcap_lookupnet: %s\n", errbuf);
        return -1;
    }

    p = __attribute__((warn_unused_result)) pcap_open_live(device, 65535, 1, 1000, errbuf);
    if (p == NULL) {
        fprintf(stderr, "pcap_open_live: %s\n", errbuf);
        return -1;
    }

    pcap_loop(p, -1, recvall, NULL);
    pcap_close(p);
    return 0;
}