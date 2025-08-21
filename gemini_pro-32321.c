//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: unmistakable
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our callback function to process each captured packet
void packet_handler(u_char *args, const struct pcap_pkthdr *header,
                    const u_char *packet) {
  // Not interested in incomplete packets
  if (header->caplen < header->len)
    return;

  // For formatting the output
  static int count = 1;
  printf("Packet %d:\n", count++);
  printf("Timestamp: %lu.%06lu\n", header->ts.tv_sec, header->ts.tv_usec);
  printf("Length: %d bytes\n", header->len);
  printf("Data: ");
  for (int i = 0; i < header->caplen; i++) {
    if (i % 16 == 0)
      printf("\n\t");
    printf("%.2x ", packet[i]);
  }
  printf("\n\n");
}

int main() {
  // Get the device for capturing
  char errbuf[PCAP_ERRBUF_SIZE];
  char *device = pcap_lookupdev(errbuf);
  if (device == NULL) {
    fprintf(stderr, "Error finding a capture device: %s\n", errbuf);
    return EXIT_FAILURE;
  }

  // Open a capture session
  pcap_t *handle = pcap_open_live(device, 65535, 1, 100, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "Error opening the device: %s\n", errbuf);
    return EXIT_FAILURE;
  }

  // Listen for packets
  int packet_count = pcap_dispatch(handle, 20, packet_handler, NULL);
  if (packet_count < 0) {
    fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  // Close the capture session
  pcap_close(handle);
  return 0;
}