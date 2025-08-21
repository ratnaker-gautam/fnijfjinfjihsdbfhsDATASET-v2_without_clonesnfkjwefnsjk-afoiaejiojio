//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap.h>

#define MAX_PACKET_LEN 1024

int main(int argc, char **argv) {
  pcap_t *pcap_handle;
  char errbuf[PCAP_ERRBUF_SIZE];
  struct bpf_program filter;
  struct pcap_pkthdr pkthdr;
  u_char packet[MAX_PACKET_LEN];
  int i, len;

  if (argc < 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    exit(1);
  }

  pcap_handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, errbuf);
  if (pcap_handle == NULL) {
    fprintf(stderr, "Couldn't open device %s: %s\n", argv[1], errbuf);
    exit(1);
  }

  if (pcap_compile(pcap_handle, &filter, "tcp and dst port 80", 0, 0) == -1) {
    fprintf(stderr, "Couldn't parse filter: %s\n", pcap_geterr(pcap_handle));
    exit(1);
  }

  if (pcap_setfilter(pcap_handle, &filter) == -1) {
    fprintf(stderr, "Couldn't set filter: %s\n", pcap_geterr(pcap_handle));
    exit(1);
  }

  while (1) {
    len = pcap_next_ex(pcap_handle, &pkthdr, &packet);
    if (len == -1) {
      fprintf(stderr, "Error reading packet: %s\n", pcap_geterr(pcap_handle));
      break;
    }

    if (len == 0) {
      continue;
    }

    printf("Packet len: %d\n", len);
    for (i = 0; i < len; i++) {
      printf("%02x ", packet[i]);
    }
    printf("\n");
  }

  pcap_close(pcap_handle);
  return 0;
}