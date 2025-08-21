//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Alan Turing
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the callback function for capturing packets
void packet_handler(u_char *user, const struct pcap_pkthdr *header,
                           const u_char *packet) {
  // Get the current time
  time_t current_time = time(NULL);
  // Convert the time to a string
  char *time_string = ctime(&current_time);

  // Print out the packet information
  printf("Packet captured at: %s", time_string);
  printf("Packet length: %d bytes\n", header->len);

  // Print out the first 16 bytes of the packet
  for (int i = 0; i < 16; i++) {
    printf("%02x ", packet[i]);
  }
  printf("\n\n");
}

int main() {
  // Define the network interface to capture packets from
  char *dev = pcap_lookupdev(NULL);
  if (dev == NULL) {
    printf("Error: Could not find a network interface to capture packets from");
    return -1;
  }

  // Open the network interface for capturing packets
  pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Error: Could not open the network interface for capturing packets");
    return -1;
  }

  // Set the filter for capturing packets
  char *filter = "ip";
  struct bpf_program fp;
  if (pcap_compile(handle, &fp, filter, 0, 0) != 0) {
    printf("Error: Could not compile the filter");
    return -1;
  }
  if (pcap_setfilter(handle, &fp) != 0) {
    printf("Error: Could not set the filter");
    return -1;
  }

  // Start capturing packets
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close the network interface
  pcap_close(handle);

  return 0;
}