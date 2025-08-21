//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: creative
// Dive into the ethereal realm with our Packet Sniffer!

#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

// Callback function to intercept incoming packets
void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  // Cast args back to our original pointer
  char *filter = (char *)args;

  // Filter out packets that don't match our criteria
  if (!strstr((char *)packet, filter)) return;

  // Print out packet details
  printf("\nPacket Details:\n");
  printf("Time: %s\n", ctime((time_t *)&header->ts.tv_sec));
  printf("Length: %d bytes\n", header->len);
  printf("Data: ");
  for (int i = 0; i < header->len; i++) {
    printf("%02x ", packet[i]); // Print hex values of each byte
  }
  printf("\n");
}

int main() {
  // Greeting from the virtual world!
  printf("Welcome to the Packet Sniffer!\n");

  // Ask the user for the filter expression
  char filter[256];
  printf("Enter your filter expression (e.g., \"tcp port 80\"): ");
  fgets(filter, sizeof(filter), stdin);

  // Open the default network interface
  char *dev = pcap_lookupdev(NULL);
  if (!dev) {
    printf("Error: Unable to find a suitable network interface!\n");
    return -1;
  }
  pcap_t *handle = pcap_open_live(dev, 100, 1, 1000, NULL);
  if (!handle) {
    printf("Error: Unable to open the network interface!\n");
    return -1;
  }

  // Compile the filter expression
  struct bpf_program bpf;
  if (pcap_compile(handle, &bpf, filter, 0, 0) == -1) {
    printf("Error: Invalid filter expression!\n");
    pcap_close(handle);
    return -1;
  }

  // Set the filter
  if (pcap_setfilter(handle, &bpf) == -1) {
    printf("Error: Unable to set the filter!\n");
    pcap_close(handle);
    return -1;
  }

  // Start the packet capture!
  printf("\nSniffing packets...\n");
  pcap_loop(handle, -1, got_packet, filter); // Capture infinite packets

  // Capture complete!
  pcap_close(handle);
  printf("\nPacket capture complete!\n");
  return 0;
}