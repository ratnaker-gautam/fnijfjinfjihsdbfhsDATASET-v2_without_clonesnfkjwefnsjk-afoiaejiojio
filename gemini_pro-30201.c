//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <time.h>
#include <arpa/inet.h>
#include <netinet/if_ether.h>

// Curiosity: Defining custom types and macros to make the code more succinct and readable
typedef struct {
  unsigned char dest_mac[6];
  unsigned char src_mac[6];
  unsigned short ether_type;
} eth_header;

typedef struct {
  unsigned char version:4;
  unsigned char header_length:4;
  unsigned char type_of_service;
  unsigned short total_length;
  unsigned short identification;
  unsigned short flags;
  unsigned char time_to_live;
  unsigned char protocol;
  unsigned short header_checksum;
  unsigned char source_ip[4];
  unsigned char destination_ip[4];
} ip_header;

typedef struct {
  unsigned char source_port;
  unsigned char dest_port;
  unsigned short seq_number;
  unsigned short ack_number;
  unsigned char header_length:4;
  unsigned char reserved:4;
  unsigned char flags;
  unsigned short window;
  unsigned short checksum;
  unsigned short urgent_ptr;
} tcp_header;

#define ETH_TYPE_IP 0x0800

// Curiosity: Function to print MAC address in a human-readable format
void print_mac(unsigned char *mac) {
  printf("%02x:%02x:%02x:%02x:%02x:%02x\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

// Curiosity: Function to print IP address in a human-readable format
void print_ip(unsigned char *ip) {
  printf("%d.%d.%d.%d\n", ip[0], ip[1], ip[2], ip[3]);
}

// Curiosity: Function to print TCP port in a human-readable format
void print_port(unsigned short port) {
  printf("%u\n", ntohs(port));
}

// Curiosity: Function to handle incoming packets and print their details
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  eth_header *eth = (eth_header *) packet;
  if (eth->ether_type == ETH_TYPE_IP) {
    ip_header *ip = (ip_header *) (packet + sizeof(eth_header));
    if (ip->protocol == 6) {
      tcp_header *tcp = (tcp_header *) (packet + sizeof(eth_header) + sizeof(ip_header));
      
      // Curiosity: Printing the details of the captured packet
      printf("Captured packet:\n");
      printf("Ethernet Header:\n");
      printf("  Destination MAC: "); print_mac(eth->dest_mac);
      printf("  Source MAC: "); print_mac(eth->src_mac);
      printf("IP Header:\n");
      printf("  Source IP: "); print_ip(ip->source_ip);
      printf("  Destination IP: "); print_ip(ip->destination_ip);
      printf("TCP Header:\n");
      printf("  Source Port: "); print_port(tcp->source_port);
      printf("  Destination Port: "); print_port(tcp->dest_port);
    }
  }
}

int main() {
  // Curiosity: Initializing the packet capturing interface
  pcap_t *handle;
  char errbuf[PCAP_ERRBUF_SIZE];
  
  // Curiosity: Opening the network device for packet capture
  handle = pcap_open_live("en0", BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "Error opening device: %s\n", errbuf);
    return -1;
  }
  
  // Curiosity: Setting the filter to capture only TCP packets
  struct bpf_program filter;
  const char *filter_string = "tcp";
  if (pcap_compile(handle, &filter, filter_string, 0, 0) == -1) {
    fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
    return -1;
  }
  
  if (pcap_setfilter(handle, &filter) == -1) {
    fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
    return -1;
  }
  
  // Curiosity: Capturing packets and handling them with the callback function
  pcap_loop(handle, -1, packet_handler, NULL);
  
  // Curiosity: Closing the packet capturing interface
  pcap_close(handle);
  
  return 0;
}