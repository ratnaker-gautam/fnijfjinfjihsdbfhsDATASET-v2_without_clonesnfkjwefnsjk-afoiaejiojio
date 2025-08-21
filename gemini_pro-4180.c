//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: futuristic
#include <stdio.h>
#include <pcap.h>

#define ETH_HDRLEN      14
#define IP_HDRLEN       20
#define UDP_HDRLEN       8

struct eth_hdr {
    unsigned char eth_dst[6];
    unsigned char eth_src[6];
    unsigned short eth_type;
};

struct ip_hdr {
    unsigned char ip_ver;
    unsigned char ip_hlen;
    unsigned short ip_len;
    unsigned short ip_id;
    unsigned short ip_fragoff;
    unsigned char ip_ttl;
    unsigned char ip_p;
    unsigned short ip_chksum;
    unsigned int ip_src;
    unsigned int ip_dst;
};

struct udp_hdr {
    unsigned short udp_src;
    unsigned short udp_dst;
    unsigned short udp_len;
    unsigned short udp_chksum;
};

void process_packet(u_char *args, const struct pcap_pkthdr *hdr, const u_char *data)
{
    struct eth_hdr *ethhdr;
    struct ip_hdr *iphdr;
    struct udp_hdr *udphdr;
    unsigned char *datastart;
    int i;

    printf("Received packet with length of %d bytes\n", hdr->len);

    ethhdr = (struct eth_hdr *)data;
    printf("\tEthernet Header:\n");
    printf("\t\tDestination MAC: ");
    for (i = 0; i < 6; i++)
        printf("%02x", ethhdr->eth_dst[i]);
    printf("\n\t\tSource MAC: ");
    for (i = 0; i < 6; i++)
        printf("%02x", ethhdr->eth_src[i]);
    printf("\n\t\tEthernet Type: %04x\n", ntohs(ethhdr->eth_type));

    if (ntohs(ethhdr->eth_type) == 0x0800) {
        iphdr = (struct ip_hdr *)(data + ETH_HDRLEN);
        printf("\tIP Header:\n");
        printf("\t\tVersion: %d\n", iphdr->ip_ver);
        printf("\t\tHeader Length: %d bytes\n", iphdr->ip_hlen * 4);
        printf("\t\tTotal Length: %d bytes\n", ntohs(iphdr->ip_len));
        printf("\t\tIdentification: %04x\n", ntohs(iphdr->ip_id));
        printf("\t\tFragment Offset: %d\n", ntohs(iphdr->ip_fragoff) & 0x1fff);
        printf("\t\tTTL: %d\n", iphdr->ip_ttl);
        printf("\t\tProtocol: %d\n", iphdr->ip_p);
        printf("\t\tChecksum: %04x\n", ntohs(iphdr->ip_chksum));
        printf("\t\tSource IP: %s\n", inet_ntoa(*(struct in_addr *)&iphdr->ip_src));
        printf("\t\tDestination IP: %s\n", inet_ntoa(*(struct in_addr *)&iphdr->ip_dst));

        if (iphdr->ip_p == IPPROTO_UDP) {
            udphdr = (struct udp_hdr *)(data + ETH_HDRLEN + IP_HDRLEN);
            printf("\tUDP Header:\n");
            printf("\t\tSource Port: %d\n", ntohs(udphdr->udp_src));
            printf("\t\tDestination Port: %d\n", ntohs(udphdr->udp_dst));
            printf("\t\tLength: %d bytes\n", ntohs(udphdr->udp_len));
            printf("\t\tChecksum: %04x\n", ntohs(udphdr->udp_chksum));

            datastart = (unsigned char *)(data + ETH_HDRLEN + IP_HDRLEN + UDP_HDRLEN);
            printf("\tData:\n");
            for (i = 0; i < ntohs(udphdr->udp_len) - UDP_HDRLEN; i++)
                printf("\t\tByte %d: %02x\n", i + 1, datastart[i]);
        }
    }

    printf("\n");
}

int main(int argc, char *argv[])
{
    char *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    bpf_u_int32 net;
    bpf_u_int32 mask;
    int i;

    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return -1;
    }

    dev = argv[1];

    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        printf("pcap_lookupnet: %s\n", errbuf);
        return -1;
    }

    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("pcap_open_live: %s\n", errbuf);
        return -1;
    }

    if (pcap_compile(handle, &fp, "udp", 0, net) == -1) {
        printf("pcap_compile: %s\n", pcap_geterr(handle));
        return -1;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        printf("pcap_setfilter: %s\n", pcap_geterr(handle));
        return -1;
    }

    pcap_loop(handle, -1, process_packet, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}