//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

// Our star-crossed lovers
struct pcap_pkthdr header;
const u_char *packet;

int main(int argc, char **argv) {
  if (argc != 3) {
    printf("Usage: pcap_romeo <interface> <filter>\n");
    return 1;
  }

  // Open the network interface
  char *errbuf = NULL;
  pcap_t *handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "pcap_open_live(): %s\n", errbuf);
    return 1;
  }

  // Compile the filter
  struct bpf_program filter;
  if (pcap_compile(handle, &filter, argv[2], 0, PCAP_NETMASK_UNKNOWN) < 0) {
    fprintf(stderr, "pcap_compile(): %s\n", pcap_geterr(handle));
    return 1;
  }

  // Set the filter
  if (pcap_setfilter(handle, &filter) < 0) {
    fprintf(stderr, "pcap_setfilter(): %s\n", pcap_geterr(handle));
    return 1;
  }

  // Romeo and Juliet
  while (1) {
    int res = pcap_next_ex(handle, &header, &packet);
    if (res == -1) {
      fprintf(stderr, "pcap_next_ex(): %s\n", pcap_geterr(handle));
      continue;
    } else if (res == -2) {
      fprintf(stderr, "pcap_next_ex(): timeout\n");
      continue;
    }

    // Print the packet
    printf("Got packet %d, size %d\n", header.len, header.caplen);
    for (int i = 0; i < header.caplen; i++) {
      printf("%02x ", packet[i]);
    }
    printf("\n\n");
  }

  // Clean up
  pcap_close(handle);
  return 0;
}