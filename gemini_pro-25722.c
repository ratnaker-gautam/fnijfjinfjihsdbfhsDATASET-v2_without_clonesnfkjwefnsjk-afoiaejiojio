//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <pcap.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <network interface>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  char *device = argv[1];
  char error_buffer[PCAP_ERRBUF_SIZE];

  // Open the network interface for packet capture.
  pcap_t *handle = pcap_open_live(
      device, 65535, 1, 1000, error_buffer);
  if (handle == NULL) {
    fprintf(stderr, "Failed to open network interface: %s\n", error_buffer);
    exit(EXIT_FAILURE);
  }

  // Define the filter to capture all packets.
  struct bpf_program filter;
  if (pcap_compile(handle, &filter, "tcp", 1, 0) == -1) {
    fprintf(stderr, "Failed to compile filter: %s\n", error_buffer);
    exit(EXIT_FAILURE);
  }

  // Set the filter on the network interface.
  if (pcap_setfilter(handle, &filter) == -1) {
    fprintf(stderr, "Failed to set filter: %s\n", error_buffer);
    exit(EXIT_FAILURE);
  }

  // Define the callback function to process each packet.
  void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get the IP header.
    struct ip *ip_header = (struct ip *)(packet + 14);

    // Get the TCP header.
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));

    // Print the source and destination addresses and port numbers.
    printf("Received packet from %s:%d to %s:%d\n", inet_ntoa(ip_header->ip_src), ntohs(tcp_header->th_sport), inet_ntoa(ip_header->ip_dst), ntohs(tcp_header->th_dport));

    // Print the data portion of the packet.
    int data_length = header->len - 14 - (ip_header->ip_hl * 4) - (tcp_header->th_off * 4);
    if (data_length > 0) {
      printf("Data: %s\n", packet + 14 + (ip_header->ip_hl * 4) + (tcp_header->th_off * 4));
    }
  }

  // Start the packet capture loop.
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close the network interface.
  pcap_close(handle);

  return 0;
}