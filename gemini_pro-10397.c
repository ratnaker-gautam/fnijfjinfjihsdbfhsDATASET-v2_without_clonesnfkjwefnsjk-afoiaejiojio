//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <time.h>

#define SNAPLEN 1518

// Packet capture callback function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  // Extract packet information
  struct ether_header *eth_header = (struct ether_header *)packet;
  struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));
  struct tcphdr *tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
  struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

  // Convert timestamps to readable format
  char timestamp[26];
  strftime(timestamp, 26, "%Y-%m-%d %H:%M:%S", localtime(&header->ts.tv_sec));

  // Display packet information
  printf("[%s]\n", timestamp);
  printf("Ethernet:\n");
  printf("  Source MAC: %02X:%02X:%02X:%02X:%02X:%02X\n", eth_header->ether_shost[0], eth_header->ether_shost[1], eth_header->ether_shost[2],
         eth_header->ether_shost[3], eth_header->ether_shost[4], eth_header->ether_shost[5]);
  printf("  Destination MAC: %02X:%02X:%02X:%02X:%02X:%02X\n", eth_header->ether_dhost[0], eth_header->ether_dhost[1], eth_header->ether_dhost[2],
         eth_header->ether_dhost[3], eth_header->ether_dhost[4], eth_header->ether_dhost[5]);
  printf("IP:\n");
  printf("  Source IP: %s\n", inet_ntoa(ip_header->ip_src));
  printf("  Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
  printf("  Protocol: %d\n", ip_header->ip_p);

  // Display TCP or UDP information based on protocol
  if (ip_header->ip_p == IPPROTO_TCP) {
    printf("TCP:\n");
    printf("  Source Port: %d\n", ntohs(tcp_header->source));
    printf("  Destination Port: %d\n", ntohs(tcp_header->dest));
  } else if (ip_header->ip_p == IPPROTO_UDP) {
    printf("UDP:\n");
    printf("  Source Port: %d\n", ntohs(udp_header->source));
    printf("  Destination Port: %d\n", ntohs(udp_header->dest));
  }
}

int main(int argc, char **argv) {
  // Check command-line arguments
  if (argc != 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open network interface for packet capture
  char errbuf[PCAP_ERRBUF_SIZE];
  pcap_t *handle = pcap_open_live(argv[1], SNAPLEN, 1, 1000, errbuf);
  if (handle == NULL) {
    printf("pcap_open_live(): %s\n", errbuf);
    return EXIT_FAILURE;
  }

  // Set packet capture filter
  struct bpf_program fp;
  if (pcap_compile(handle, &fp, "tcp and port 80", 1, 0) == -1) {
    printf("pcap_compile(): %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }
  if (pcap_setfilter(handle, &fp) == -1) {
    printf("pcap_setfilter(): %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  // Start packet capture
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close packet capture interface
  pcap_close(handle);
  return EXIT_SUCCESS;
}