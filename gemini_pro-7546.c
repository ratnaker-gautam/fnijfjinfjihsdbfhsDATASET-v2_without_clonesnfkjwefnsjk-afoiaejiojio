//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <time.h>

#define MAXBYTES2CAPTURE 2048

void process_packet(u_char *user, const struct pcap_pkthdr *hdr, const u_char *bytes);
void print_ip_header(const struct ip *ip);
void print_tcp_header(const struct tcphdr *tcp);
void print_udp_header(const struct udphdr *udp);
void print_data(const u_char *data, int length);

int main() {
  char *dev = NULL;
  char errbuf[PCAP_ERRBUF_SIZE];
  pcap_t *handle;
  struct bpf_program fp;
  char filter_exp[] = "tcp and port 80";
  bpf_u_int32 netmask;
  bpf_u_int32 ip;

  // Find a device to capture on
  dev = pcap_lookupdev(errbuf);
  if (dev == NULL) {
    fprintf(stderr, "Error finding a device to capture on: %s\n", errbuf);
    return -1;
  }

  // Get the network address and mask for the device
  if (pcap_lookupnet(dev, &ip, &netmask, errbuf) == -1) {
    fprintf(stderr, "Error getting network address and mask for %s: %s\n", dev, errbuf);
    return -1;
  }

  // Open the device for capturing packets
  handle = pcap_open_live(dev, MAXBYTES2CAPTURE, 1, 1000, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "Error opening device %s for capturing packets: %s\n", dev, errbuf);
    return -1;
  }

  // Compile the filter expression
  if (pcap_compile(handle, &fp, filter_exp, 0, netmask) == -1) {
    fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
    return -1;
  }

  // Set the filter
  if (pcap_setfilter(handle, &fp) == -1) {
    fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
    return -1;
  }

  // Start capturing packets
  pcap_loop(handle, -1, process_packet, NULL);

  // Close the device
  pcap_close(handle);

  return 0;
}

void process_packet(u_char *user, const struct pcap_pkthdr *hdr, const u_char *bytes) {
  const struct ether_header *ethernet;
  const struct ip *ip;
  const struct tcphdr *tcp;
  const struct udphdr *udp;
  int length;

  // Get the Ethernet header
  ethernet = (struct ether_header *)bytes;

  // Check if the packet is an IP packet
  if (ntohs(ethernet->ether_type) != ETHERTYPE_IP) {
    return;
  }

  // Get the IP header
  ip = (struct ip *)(bytes + sizeof(struct ether_header));

  // Check if the packet is a TCP packet
  if (ip->ip_p == IPPROTO_TCP) {
    // Get the TCP header
    tcp = (struct tcphdr *)(bytes + sizeof(struct ether_header) + sizeof(struct ip));

    // Print the IP and TCP headers
    print_ip_header(ip);
    print_tcp_header(tcp);

    // Get the data length
    length = hdr->len - (sizeof(struct ether_header) + sizeof(struct ip) + sizeof(struct tcphdr));

    // Print the data
    print_data(bytes + sizeof(struct ether_header) + sizeof(struct ip) + sizeof(struct tcphdr), length);
  } else if (ip->ip_p == IPPROTO_UDP) {
    // Get the UDP header
    udp = (struct udphdr *)(bytes + sizeof(struct ether_header) + sizeof(struct ip));

    // Print the IP and UDP headers
    print_ip_header(ip);
    print_udp_header(udp);

    // Get the data length
    length = hdr->len - (sizeof(struct ether_header) + sizeof(struct ip) + sizeof(struct udphdr));

    // Print the data
    print_data(bytes + sizeof(struct ether_header) + sizeof(struct ip) + sizeof(struct udphdr), length);
  }
}

void print_ip_header(const struct ip *ip) {
  char src_ip[INET_ADDRSTRLEN];
  char dst_ip[INET_ADDRSTRLEN];

  // Convert the IP addresses to strings
  inet_ntop(AF_INET, &ip->ip_src.s_addr, src_ip, INET_ADDRSTRLEN);
  inet_ntop(AF_INET, &ip->ip_dst.s_addr, dst_ip, INET_ADDRSTRLEN);

  // Print the IP header
  printf("IP Header\n");
  printf("Version: %u\n", ip->ip_v);
  printf("Header Length: %u bytes\n", ip->ip_hl * 4);
  printf("Type of Service: %u\n", ip->ip_tos);
  printf("Total Length: %u bytes\n", ntohs(ip->ip_len));
  printf("Identification: %u\n", ntohs(ip->ip_id));
  printf("Flags: %u\n", ntohs(ip->ip_off) & IP_OFFMASK);
  printf("Fragment Offset: %u\n", ntohs(ip->ip_off) & IP_OFFMASK);
  printf("Time to Live: %u\n", ip->ip_ttl);
  printf("Protocol: %u\n", ip->ip_p);
  printf("Header Checksum: %u\n", ntohs(ip->ip_sum));
  printf("Source Address: %s\n", src_ip);
  printf("Destination Address: %s\n\n", dst_ip);
}

void print_tcp_header(const struct tcphdr *tcp) {
  // Print the TCP header
  printf("TCP Header\n");
  printf("Source Port: %u\n", ntohs(tcp->th_sport));
  printf("Destination Port: %u\n", ntohs(tcp->th_dport));
  printf("Sequence Number: %u\n", ntohl(tcp->th_seq));
  printf("Acknowledgement Number: %u\n", ntohl(tcp->th_ack));
  printf("Header Length: %u bytes\n", tcp->th_off * 4);
  printf("Flags: %u\n", tcp->th_flags);
  printf("Window Size: %u\n", ntohs(tcp->th_win));
  printf("Checksum: %u\n", ntohs(tcp->th_sum));
  printf("Urgent Pointer: %u\n\n", ntohs(tcp->th_urp));
}

void print_udp_header(const struct udphdr *udp) {
  // Print the UDP header
  printf("UDP Header\n");
  printf("Source Port: %u\n", ntohs(udp->uh_sport));
  printf("Destination Port: %u\n", ntohs(udp->uh_dport));
  printf("Length: %u bytes\n", ntohs(udp->uh_ulen));
  printf("Checksum: %u\n\n", ntohs(udp->uh_sum));
}

void print_data(const u_char *data, int length) {
  int i;

  // Print the data
  printf("Data\n");
  for (i = 0; i < length; i++) {
    printf("%02x ", data[i]);
  }
  printf("\n\n");
}