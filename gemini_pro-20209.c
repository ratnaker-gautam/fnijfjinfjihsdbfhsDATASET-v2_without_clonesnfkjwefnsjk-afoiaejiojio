//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: happy
#include <stdio.h>
#include <pcap.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BYTES 2048

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  printf("Yay! We got a packet!\n");

  // Let's peek inside
  int i;
  char *mac_src = (char *)malloc(18); // MAC address has 6 bytes, but we add 2 for ':' and '\0'
  char *mac_dst = (char *)malloc(18);

  memcpy(mac_src, packet, 6);
  for (i = 0; i < 5; i++) {
    mac_src[i * 3 + 2] = ':';
  }
  mac_src[17] = '\0';
  memcpy(mac_dst, packet + 6, 6);
  for (i = 0; i < 5; i++) {
    mac_dst[i * 3 + 2] = ':';
  }
  mac_dst[17] = '\0';

  printf("Source MAC: %s\n", mac_src);
  printf("Destination MAC: %s\n", mac_dst);

  free(mac_src);
  free(mac_dst);
}

int main() {
  // Let's get our network interface
  char *dev;
  dev = pcap_lookupdev(NULL);
  if (dev == NULL) {
    printf("Oops! Couldn't find your network interface.\n");
    return -1;
  }
  printf("Yay! Using %s as our network interface.\n", dev);

  // We need a pcap_t handle to work with packets
  pcap_t *handle;
  handle = pcap_open_live(dev, MAX_BYTES, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Oops! Error opening the network device.\n");
    return -1;
  }
  printf("Alright! We're now listening for packets.\n");

  // We'll capture 10 packets
  int num_packets = 10;

  // Let's rock and roll!
  pcap_loop(handle, num_packets, got_packet, NULL);

  // Cleanup
  pcap_close(handle);
  printf("We've captured all the packets. Thanks for playing!\n");
  return 0;
}