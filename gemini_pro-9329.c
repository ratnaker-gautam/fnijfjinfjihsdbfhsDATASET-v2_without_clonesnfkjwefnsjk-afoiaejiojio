//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: enthusiastic
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <signal.h>
#include <sys/time.h>

#define MAX_BYTES 2048

void packet_handler(u_char *args, const struct pcap_pkthdr *header, u_char *packet) {
  struct in_addr *addr;
  printf("Packet captured at %s\n", ctime((const time_t *)&header->ts.tv_sec));
  printf("Packet length: %d\n", header->len);
  printf("Capture length: %d\n", header->caplen);
  printf("Packet data:\n");
  for (int i = 0; i < header->caplen; i++) {
    printf("%02X ", packet[i]);
    if ((i + 1) % 16 == 0) {
      printf("\n");
    }
  }
  printf("\n");
  printf("Source IP: %s\n", inet_ntoa(*((struct in_addr *)packet)));
  printf("Destination IP: %s\n", inet_ntoa(*((struct in_addr *)(packet + 16))));
  printf("Source Port: %d\n", ntohs(*((unsigned short *)(packet + 34))));
  printf("Destination Port: %d\n", ntohs(*((unsigned short *)(packet + 36))));
  printf("\n");
}

int main(int argc, char **argv) {
  pcap_t *handle;
  char *device;
  char errbuf[PCAP_ERRBUF_SIZE];
  struct bpf_program fp;
  char filter_exp[] = "tcp and port 80";
  bpf_u_int32 netmask;
  int promiscuous = 1;
  int timeout_ms = 1000;
  char *filename = argv[1];

  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  // Open the capture file
  handle = pcap_open_offline(filename, errbuf);
  if (handle == NULL) {
    printf("Error opening capture file: %s\n", errbuf);
    exit(1);
  }

  // Set the filter expression
  if (pcap_compile(handle, &fp, filter_exp, 0, netmask) == -1) {
    printf("Error compiling filter expression: %s\n", pcap_geterr(handle));
    exit(1);
  }
  if (pcap_setfilter(handle, &fp) == -1) {
    printf("Error setting filter: %s\n", pcap_geterr(handle));
    exit(1);
  }

  // Start the capture loop
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close the capture file
  pcap_close(handle);

  return 0;
}