//Code Llama-13B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: paranoid
// A paranoid C packet capturer using the pcap library

#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>

// Global variables
pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];
struct bpf_program fp;
struct pcap_pkthdr header;
const u_char *packet;

int main(int argc, char *argv[]) {
  // Check if the correct number of arguments were passed
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <interface> <filter>\n", argv[0]);
    exit(1);
  }

  // Open the interface
  handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "Couldn't open device %s: %s\n", argv[1], errbuf);
    exit(2);
  }

  // Compile the filter
  if (pcap_compile(handle, &fp, argv[2], 0, PCAP_NETMASK_UNKNOWN) == -1) {
    fprintf(stderr, "Couldn't parse filter %s: %s\n", argv[2], pcap_geterr(handle));
    exit(3);
  }

  // Set the filter
  if (pcap_setfilter(handle, &fp) == -1) {
    fprintf(stderr, "Couldn't set filter %s: %s\n", argv[2], pcap_geterr(handle));
    exit(4);
  }

  // Loop through the packets
  while (1) {
    // Get the next packet
    packet = pcap_next(handle, &header);

    // Check if the packet is valid
    if (packet == NULL) {
      fprintf(stderr, "Couldn't get packet: %s\n", pcap_geterr(handle));
      break;
    }

    // Print the packet
    printf("Packet number %d, length %d\n", header.len, header.caplen);
    for (int i = 0; i < header.caplen; i++) {
      printf("%02X ", packet[i]);
    }
    printf("\n");
  }

  // Close the interface
  pcap_close(handle);

  return 0;
}