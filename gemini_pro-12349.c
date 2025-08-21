//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pcap.h>
#include <net/ethernet.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFLEN 1500

int main() {
  char *dev = "wlan0";
  char *filter = "type mgt subtype probe-req";
  pcap_t *handle;
  struct bpf_program fp;
  char buf[BUFLEN];
  struct ether_header *eth;
  char *src_mac;
  char *ssid;
  int i;

  handle = pcap_open_live(dev, BUFLEN, 1, 1000, NULL);
  if (handle == NULL) {
    fprintf(stderr, "Couldn't open device %s: %s\n", dev, pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  if (pcap_compile(handle, &fp, filter, 0, 0) == -1) {
    fprintf(stderr, "Couldn't compile filter: %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  if (pcap_setfilter(handle, &fp) == -1) {
    fprintf(stderr, "Couldn't set filter: %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  printf("Scanning for wireless networks:\n");

  while (1) {
    struct pcap_pkthdr *header;

    int res = pcap_next_ex(handle, &header, (const unsigned char **)&buf);

    if (res == -1) {
      fprintf(stderr, "Error reading packet: %s\n", pcap_geterr(handle));
      break;
    } else if (res == 0) {
      continue;
    }

    eth = (struct ether_header *)buf;
    src_mac = ether_ntoa((struct ether_addr *)eth->ether_shost);
    ssid = buf + 36;

    printf("  SSID: %s\n  MAC: %s\n", ssid, src_mac);

    // Print signal strength
    i = buf[47] - 100;
    if (i > 0) {
      printf("  Signal strength: %ddBm\n", i);
    } else {
      printf("  Signal strength: %ddBm\n", i - 255);
    }

    printf("\n");
  }

  pcap_close(handle);
  return EXIT_SUCCESS;
}