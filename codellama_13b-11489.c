//Code Llama-13B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: single-threaded
#include <pcap.h>
  #include <stdio.h>
  #include <stdlib.h>

  #define ETH_ALEN 6
  #define IP_ALEN 4

  struct ethhdr {
    unsigned char h_dest[ETH_ALEN];
    unsigned char h_source[ETH_ALEN];
    unsigned short h_proto;
  } __attribute__((packed));

  struct iphdr {
    unsigned char ihl:4;
    unsigned char version:4;
    unsigned char tos;
    unsigned short tot_len;
    unsigned short id;
    unsigned short frag_off;
    unsigned char ttl;
    unsigned char protocol;
    unsigned short check;
    unsigned int saddr;
    unsigned int daddr;
  } __attribute__((packed));

  struct ip_pkt {
    struct ethhdr eth;
    struct iphdr ip;
    unsigned char payload[];
  } __attribute__((packed));

  void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip_pkt *ip_pkt = (struct ip_pkt *) packet;
    printf("IP packet received: src=%u.%u.%u.%u, dst=%u.%u.%u.%u\n",
      (ip_pkt->ip.saddr >> 24) & 0xff,
      (ip_pkt->ip.saddr >> 16) & 0xff,
      (ip_pkt->ip.saddr >> 8) & 0xff,
      ip_pkt->ip.saddr & 0xff,
      (ip_pkt->ip.daddr >> 24) & 0xff,
      (ip_pkt->ip.daddr >> 16) & 0xff,
      (ip_pkt->ip.daddr >> 8) & 0xff,
      ip_pkt->ip.daddr & 0xff);
  }

  int main() {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    handle = pcap_open_live("eth0", BUFSIZ, 0, 1000, errbuf);
    if (handle == NULL) {
      fprintf(stderr, "Couldn't open device %s: %s\n", "eth0", errbuf);
      return 1;
    }

    pcap_loop(handle, 0, handle_packet, NULL);

    return 0;
  }