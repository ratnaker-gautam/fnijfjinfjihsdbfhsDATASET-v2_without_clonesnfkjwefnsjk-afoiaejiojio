//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: recursive
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

/* Callback function that is called for each captured packet */
void packet_callback(u_char *arg, const struct pcap_pkthdr *header, const u_char *packet) {
  printf("Packet received with length %d\n", header->len);
  printf("Data: ");
  for (int i = 0; i < header->len; i++) {
    printf("%02x ", packet[i]);
  }
  printf("\n\n");

  // Recursively call the packet_callback function for the remaining packets in the capture
  const u_char *next_packet = packet + header->caplen;
  int remaining_len = header->len - header->caplen;
  if (remaining_len > 0) {
    packet_callback(arg, header, next_packet);
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *interface = argv[1];
  char errbuf[PCAP_ERRBUF_SIZE];

  // Open the network interface for packet capture
  pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    printf("Error opening interface: %s\n", errbuf);
    return EXIT_FAILURE;
  }

  // Start the packet capture loop
  if (pcap_loop(handle, -1, packet_callback, NULL) < 0) {
    printf("Error in packet capture loop: %s\n", pcap_geterr(handle));
    pcap_close(handle);
    return EXIT_FAILURE;
  }

  // Close the network interface
  pcap_close(handle);
  return EXIT_SUCCESS;
}