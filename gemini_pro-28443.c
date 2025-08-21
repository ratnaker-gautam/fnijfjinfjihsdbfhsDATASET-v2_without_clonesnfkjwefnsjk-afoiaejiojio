//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: lively
#include <stdio.h>
#include <pcap.h>
#include <arpa/inet.h>

void pcap_got_a_packet(u_char *user, const struct pcap_pkthdr *h, const u_char *bytes) {
  printf("Got a packet!\n");
  printf("Packet length: %d bytes\n", h->len);
  printf("Destination MAC: ");

  int i;
  for (i = 0; i < 6; ++i) {
    printf("%02x:", bytes[i]);
  }
  printf("\n");

  printf("Source MAC: ");
  for (i = 6; i < 12; ++i) {
    printf("%02x:", bytes[i]);
  }
  printf("\n");

  printf("IP version: %d\n", bytes[14] >> 4);
  printf("IP header length: %d bytes\n", (bytes[14] & 0x0F) * 4);
  printf("IP source address: %d.%d.%d.%d\n", bytes[26], bytes[27], bytes[28], bytes[29]);
  printf("IP destination address: %d.%d.%d.%d\n", bytes[30], bytes[31], bytes[32], bytes[33]);

  printf("Transport layer protocol: ");
  switch (bytes[23]) {
    case 1:
      printf("ICMP");
      break;
    case 6:
      printf("TCP");
      break;
    case 17:
      printf("UDP");
      break;
    default:
      printf("Unknown");
      break;
  }
  printf("\n");

  printf("Transport layer source port: %d\n", ntohs(*(short *)(bytes + 34)));
  printf("Transport layer destination port: %d\n", ntohs(*(short *)(bytes + 36)));

  printf("\n\n");
}

int main() {
  char *device;
  char errbuf[PCAP_ERRBUF_SIZE];
  pcap_t *handle;
  struct bpf_program fp;
  char filter_exp[] = "tcp";

  device = pcap_lookupdev(errbuf);
  if (device == NULL) {
    fprintf(stderr, "Could not find a network device: %s\n", errbuf);
    return 1;
  }

  handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "Could not open live capture device: %s\n", errbuf);
    return 1;
  }

  if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
    fprintf(stderr, "Could not compile filter expression: %s\n", pcap_geterr(handle));
    return 1;
  }

  if (pcap_setfilter(handle, &fp) == -1) {
    fprintf(stderr, "Could not set filter: %s\n", pcap_geterr(handle));
    return 1;
  }

  pcap_loop(handle, -1, pcap_got_a_packet, NULL);

  pcap_close(handle);

  return 0;
}