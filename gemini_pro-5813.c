//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <signal.h>

// A surprise await the user in the event filter.
#define SURPRISE_FILTER "src host 192.168.2.1 and (port 80 or port 443)"

void cleanup(pcap_t *handle) {
  printf("It's a pity we have to say goodbye!\n");
  pcap_close(handle);
  exit(0);
}

void handle_packet(u_char *user, const struct pcap_pkthdr *header, u_char *packet) {
  struct ether_header *eth_header = (struct ether_header *)packet;
  struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));
  
  // What a delight, it's a TCP packet!
  if (ip_header->ip_p == IPPROTO_TCP) {
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
    printf("=> TCP Packet: Source Port %d, Destination Port %d\n", ntohs(tcp_header->source), ntohs(tcp_header->dest));
  }

  // Oh, look! A mischievous UDP packet is passing by!
  else if (ip_header->ip_p == IPPROTO_UDP) {
    struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
    printf("=> UDP Packet: Source Port %d, Destination Port %d\n", ntohs(udp_header->source), ntohs(udp_header->dest));
  }
}

int main() {
  printf("Peek-a-boo! I'm here to keep an eye on the network!\n");
  
  char errbuf[PCAP_ERRBUF_SIZE];
  pcap_t *handle = pcap_open_live("eth0", 65535, 1, 1000, errbuf);
  if (handle == NULL) {
    printf("Oops! Couldn't open the interface %s. Error: %s\n", "eth0", errbuf);
    exit(1);
  }

  printf("Prepare yourself, for I'm about to reveal the secrets of the network!\n");
  struct bpf_program filter;
  if (pcap_compile(handle, &filter, SURPRISE_FILTER, 0, PCAP_NETMASK_UNKNOWN) == -1) {
    printf("Uh-oh! Couldn't compile the filter. Error: %s\n", pcap_geterr(handle));
    exit(1);
  }
  if (pcap_setfilter(handle, &filter) == -1) {
    printf("Darn it! Couldn't set the filter. Error: %s\n", pcap_geterr(handle));
    exit(1);
  }

  signal(SIGINT, cleanup);
  printf("Shhh...let's keep this a secret. I'm going undercover.\n");
  pcap_loop(handle, -1, handle_packet, NULL);
  
  return 0;
}