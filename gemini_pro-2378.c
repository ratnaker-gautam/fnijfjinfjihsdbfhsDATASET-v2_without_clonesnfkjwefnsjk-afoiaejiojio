//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: optimized
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define MAX_BYTES_PER_PACKET 65536

// This function will be called by pcap_loop() for each packet captured
void packet_handler(u_char *args, const struct pcap_pkthdr *header,
                     const u_char *packet) {
  // Get the IP header from the packet
  struct ip *ip_header = (struct ip *)(packet + sizeof(struct ether_header));

  // Print the source and destination IP addresses
  char src_ip[INET_ADDRSTRLEN];
  char dst_ip[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
  inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);
  printf("Source IP: %s\n", src_ip);
  printf("Destination IP: %s\n", dst_ip);

  // Get the TCP or UDP header from the packet
  if (ip_header->ip_p == IPPROTO_TCP) {
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

    // Print the source and destination TCP ports
    printf("Source port: %d\n", ntohs(tcp_header->th_sport));
    printf("Destination port: %d\n", ntohs(tcp_header->th_dport));
  } else if (ip_header->ip_p == IPPROTO_UDP) {
    struct udphdr *udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

    // Print the source and destination UDP ports
    printf("Source port: %d\n", ntohs(udp_header->uh_sport));
    printf("Destination port: %d\n", ntohs(udp_header->uh_dport));
  }

  // Print the packet data (up to MAX_BYTES_PER_PACKET bytes)
  int data_len = header->len - sizeof(struct ether_header) - sizeof(struct ip) - sizeof(struct tcphdr);
  if (data_len > MAX_BYTES_PER_PACKET) {
    data_len = MAX_BYTES_PER_PACKET;
  }
  printf("Packet data: ");
  for (int i = 0; i < data_len; i++) {
    printf("%02x", packet[sizeof(struct ether_header) + sizeof(struct ip) + sizeof(struct tcphdr) + i]);
  }
  printf("\n\n");
}

int main(int argc, char *argv[]) {
  // Check if the user specified an interface
  if (argc != 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    return -1;
  }

  // Open the specified interface
  char *interface = argv[1];
  pcap_t *handle = pcap_open_live(interface, 65536, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Error opening interface %s\n", interface);
    return -1;
  }

  // Start capturing packets
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close the interface
  pcap_close(handle);

  return 0;
}