//Code Llama-13B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: curious
/*
 * A curious C Packet Capturer with pcap library example program
 */

#include <stdio.h>
#include <pcap.h>

int main(int argc, char *argv[]) {
  // Check for the correct number of arguments
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <interface> <pcap-file>\n", argv[0]);
    return 1;
  }

  // Get the interface and pcap file from the command line arguments
  char *interface = argv[1];
  char *pcap_file = argv[2];

  // Open the pcap file for writing
  pcap_t *pcap = pcap_open_dead(DLT_EN10MB, 65535);
  if (pcap == NULL) {
    fprintf(stderr, "Error opening pcap file\n");
    return 1;
  }

  // Set the pcap file for the interface
  if (pcap_set_snaplen(pcap, 65535) == -1 ||
      pcap_set_promisc(pcap, 1) == -1 ||
      pcap_set_timeout(pcap, 1000) == -1 ||
      pcap_activate(pcap) == -1) {
    fprintf(stderr, "Error setting pcap options\n");
    pcap_close(pcap);
    return 1;
  }

  // Loop forever, capturing packets
  while (1) {
    // Capture a packet
    struct pcap_pkthdr *header;
    const u_char *packet;
    int ret = pcap_next_ex(pcap, &header, &packet);

    // Check for errors
    if (ret == -1) {
      fprintf(stderr, "Error capturing packet\n");
      pcap_close(pcap);
      return 1;
    } else if (ret == 0) {
      break;
    }

    // Print the packet data
    printf("%s\n", packet);
  }

  // Close the pcap file
  pcap_close(pcap);

  return 0;
}