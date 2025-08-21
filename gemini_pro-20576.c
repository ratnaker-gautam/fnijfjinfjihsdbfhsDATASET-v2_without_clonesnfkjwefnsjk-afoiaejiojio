//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/in.h>

#define MAX_PACKET_SIZE 1024

struct wifi_header {
  uint8_t fc1;
  uint8_t fc2;
  uint8_t duration[2];
  uint8_t dest_mac[6];
  uint8_t src_mac[6];
  uint8_t bssid[6];
  uint16_t seq_num;
};

struct wifi_probe_request {
  uint8_t ssid_len;
  uint8_t ssid[32];
};

void print_ssid(uint8_t *ssid, uint8_t ssid_len) {
  printf("SSID: ");
  for (int i = 0; i < ssid_len; i++) {
    printf("%c", ssid[i]);
  }
  printf("\n");
}

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  struct wifi_header *wifi_hdr = (struct wifi_header *)packet;

  if (wifi_hdr->fc1 & 0x80) {
    // This is a Probe Request frame
    struct wifi_probe_request *probe_req = (struct wifi_probe_request *)(packet + sizeof(struct wifi_header));

    print_ssid(probe_req->ssid, probe_req->ssid_len);
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    return -1;
  }

  char *interface = argv[1];

  pcap_t *handle = pcap_open_live(interface, MAX_PACKET_SIZE, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Error opening interface %s\n", interface);
    return -1;
  }

  pcap_loop(handle, -1, got_packet, NULL);

  pcap_close(handle);

  return 0;
}