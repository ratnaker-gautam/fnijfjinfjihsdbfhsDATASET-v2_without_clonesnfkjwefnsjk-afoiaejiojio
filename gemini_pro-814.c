//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

int main() {
  // Open a live capture device with a buffer size of 65535 bytes.
  char *dev = pcap_lookupdev(NULL);
  if (dev == NULL) {
    printf("No suitable capture device found.");
    return 1;
  }
  pcap_t *handle = pcap_open_live(dev, 65535, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Error opening capture device.");
    return 1;
  }

  // Compile a filter that will only capture packets with the source or destination IP address of 192.168.1.1.
  struct bpf_program filter;
  if (pcap_compile(handle, &filter, "src host 192.168.1.1 or dst host 192.168.1.1", 1, 0) != 0) {
    printf("Error compiling filter.");
    return 1;
  }

  // Set the filter on the capture device.
  if (pcap_setfilter(handle, &filter) != 0) {
    printf("Error setting filter.");
    return 1;
  }

  // Define a callback function that will be called for each packet that is captured.
  void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *bytes) {
    // Print the packet header information.
    printf("Packet length: %d\n", header->len);
    printf("Capture time: %s\n", ctime((const time_t *)&header->ts.tv_sec));

    // Print the packet data in hexadecimal format.
    for (int i = 0; i < header->len; i++) {
      printf("%02X", bytes[i]);
    }
    printf("\n\n");
  }

  // Start capturing packets.
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close the capture device.
  pcap_close(handle);

  return 0;
}