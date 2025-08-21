//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>

#define PROMISCUOUS 1
#define SNAPLEN 65535

struct beacon_frame {
  unsigned char preamble[8];
  unsigned char da[6];
  unsigned char sa[6];
  unsigned char bssid[6];
  unsigned short fctrl;
  unsigned short dur;
  unsigned char seq_ctrl[2];
  unsigned char addr1[6];
  unsigned char addr2[6];
  unsigned char addr3[6];
  unsigned char ssid[32];
  unsigned short beacon_int;
  unsigned short capabilities;
} __attribute__((packed));

void print_bssid(unsigned char *bssid) {
  for (int i = 0; i < 6; i++) {
    printf("%02x:", bssid[i]);
  }
  printf("\b ");
}

void print_ssid(unsigned char *ssid) {
  printf("%s", ssid);
}

void callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  struct beacon_frame *beacon = (struct beacon_frame *)packet;

  if (beacon->fctrl & 0x80) {
    print_bssid(beacon->bssid);
    print_ssid(beacon->ssid);
    printf("\n");
  }
}

int main() {
  char *dev;
  pcap_t *handle;
  char errbuf[PCAP_ERRBUF_SIZE];
  struct bpf_program fp;

  if ((dev = pcap_lookupdev(errbuf)) == NULL) {
    fprintf(stderr, "pcap_lookupdev(): %s\n", errbuf);
    return 1;
  }

  if ((handle = pcap_open_live(dev, SNAPLEN, PROMISCUOUS, 1000, errbuf)) == NULL) {
    fprintf(stderr, "pcap_open_live(): %s\n", errbuf);
    return 1;
  }

  if (pcap_compile(handle, &fp, "type management and subtype beacon", 1, 0) == -1) {
    fprintf(stderr, "pcap_compile(): %s\n", pcap_geterr(handle));
    return 1;
  }

  if (pcap_setfilter(handle, &fp) == -1) {
    fprintf(stderr, "pcap_setfilter(): %s\n", pcap_geterr(handle));
    return 1;
  }

  pcap_loop(handle, -1, callback, NULL);

  pcap_close(handle);

  return 0;
}