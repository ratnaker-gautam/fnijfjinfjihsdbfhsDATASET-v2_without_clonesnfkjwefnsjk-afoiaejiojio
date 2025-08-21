//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: paranoid
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  char *device = "eth0";
  char *filter = "tcp and port 80";
  char *filename = "capture.pcap";
  char *errbuf;
  pcap_t *handle;
  struct bpf_program fp;
  struct pcap_pkthdr header;
  const u_char *packet;
  int res;

  // Open the device for capturing packets
  handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    fprintf(stderr, "Couldn't open device: %s\n", errbuf);
    return EXIT_FAILURE;
  }

  // Compile the filter expression
  if (pcap_compile(handle, &fp, filter, 0, 0) == -1) {
    fprintf(stderr, "Couldn't parse filter: %s\n", pcap_geterr(handle));
    pcap_close(handle);
    return EXIT_FAILURE;
  }

  // Set the filter on the device
  if (pcap_setfilter(handle, &fp) == -1) {
    fprintf(stderr, "Couldn't set filter: %s\n", pcap_geterr(handle));
    pcap_close(handle);
    return EXIT_FAILURE;
  }

  // Open the file for writing packets
  FILE *fpcap = fopen(filename, "w");
  if (fpcap == NULL) {
    fprintf(stderr, "Couldn't open file: %s\n", filename);
    pcap_close(handle);
    return EXIT_FAILURE;
  }

  // Capture packets
  while (1) {
    res = pcap_next_ex(handle, &header, &packet);
    if (res == -1) {
      fprintf(stderr, "Couldn't capture packet: %s\n", pcap_geterr(handle));
      break;
    } else if (res == 0) {
      continue;
    }

    // Write the packet to the file
    fwrite(&header, sizeof(header), 1, fpcap);
    fwrite(packet, header.len, 1, fpcap);
  }

  // Close the device and the file
  pcap_close(handle);
  fclose(fpcap);

  return EXIT_SUCCESS;
}