//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Linus Torvalds
#include <pcap/pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our callback function
void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  static int count = 1;
  printf("\nPacket number %d\n", count);
  printf("Packet length: %d\n", header->len);
  printf("Capture length: %d\n", header->caplen);
  printf("Timestamp: %ld.%06ld\n", header->ts.tv_sec, header->ts.tv_usec);
  printf("Payload:\n");
  for (int i = 0; i < header->caplen; i++) {
    printf("%02x ", packet[i]);
  }
  printf("\n--------------------------------------------------------\n");
  count++;
}

int main() {
  // Open the device
  char *device = pcap_lookupdev(NULL);
  if (device == NULL) {
    perror("pcap_lookupdev");
    return EXIT_FAILURE;
  }
  pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, NULL);
  if (handle == NULL) {
    perror("pcap_open_live");
    return EXIT_FAILURE;
  }

  // Set the filter
  struct bpf_program fp;
  if (pcap_compile(handle, &fp, "tcp", 0, PCAP_NETMASK_UNKNOWN) == -1) {
    perror("pcap_compile");
    return EXIT_FAILURE;
  }
  if (pcap_setfilter(handle, &fp) == -1) {
    perror("pcap_setfilter");
    return EXIT_FAILURE;
  }

  // Start the capture
  pcap_loop(handle, -1, got_packet, NULL);

  // Close the handle
  pcap_close(handle);

  return EXIT_SUCCESS;
}