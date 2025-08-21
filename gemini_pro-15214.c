//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: enthusiastic
#include <pcap.h>
#include <stdio.h>

// Our intrepid packet-sniffing function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  // Let's introduce our sleuths:
  time_t timestamp;
  int length;

  // Grabbing the time stamp, the moment our packet was born
  timestamp = header->ts.tv_sec;

  // Uncovering the length of the packet, its secret message's size
  length = header->len;

  // Time to print our findings:
  printf("Time stamp: %s\n", ctime(&timestamp));
  printf("Packet length: %d bytes\n", length);
  printf("Packet data:");

  // Let's peek into the packet's contents, one byte at a time
  for (int i = 0; i < length; i++) {
    printf(" %02X", packet[i]);
  }

  printf("\n\n");
}

int main() {
  // Our network interface, the gateway to the digital world
  char *interface = "eth0";

  // The filter expression, our secret decoder ring
  char *filter = "ip";

  // Our pcap sleuth, ready to sniff out the packets
  pcap_t *handle;

  // Opening the interface, like a portal to the network's secrets
  handle = pcap_open_live(interface, BUFSIZ, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Error opening the interface!\n");
    return -1;
  }

  // Setting the filter, our gatekeeper for the packets we seek
  if (pcap_compile(handle, &filter, NULL, 0, 0) == -1) {
    printf("Error compiling the filter!\n");
    return -1;
  }

  // Setting the packet handler, our trusty sidekick
  pcap_loop(handle, -1, packet_handler, NULL);

  // Closing the interface, sealing the portal to the digital realm
  pcap_close(handle);

  return 0;
}