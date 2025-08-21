//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/ethernet.h>

#define MAX_BYTES_TO_CAPTURE 2048

/* Function to print the data in a packet */
void print_data(const u_char *data, int size) {
  int i;
  for (i = 0; i < size; i++) {
    printf("%02x ", data[i]);
  }
  printf("\n");
}

/* Function to print the header of a packet */
void print_header(const struct pcap_pkthdr *header) {
  printf("Packet length: %d\n", header->len);
  printf("Number of bytes captured: %d\n", header->caplen);
  printf("Timestamp: %s\n", ctime((const time_t *)&header->ts.tv_sec));
}

/* Function to handle each packet that is captured */
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
  printf("----------------------------------------------------\n");
  print_header(header);
  print_data(packet, header->caplen);
}

/* Main function */
int main() {
  char error_buffer[PCAP_ERRBUF_SIZE];
  pcap_t *handle;
  struct bpf_program filter;
  char *filter_exp = "tcp";
  bpf_u_int32 netmask;
  bpf_u_int32 ip;

  // Get the device to capture packets from
  char *device = pcap_lookupdev(error_buffer);
  if (device == NULL) {
    fprintf(stderr, "Error getting device: %s\n", error_buffer);
    return EXIT_FAILURE;
  }

  // Open the device for capturing packets
  handle = pcap_open_live(device, MAX_BYTES_TO_CAPTURE, 1, 1000, error_buffer);
  if (handle == NULL) {
    fprintf(stderr, "Error opening device: %s\n", error_buffer);
    return EXIT_FAILURE;
  }

  // Compile the filter expression
  if (pcap_compile(handle, &filter, filter_exp, 0, ip) != 0) {
    fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  // Set the filter on the capture handle
  if (pcap_setfilter(handle, &filter) != 0) {
    fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
    return EXIT_FAILURE;
  }

  // Capture packets
  pcap_loop(handle, -1, packet_handler, NULL);

  // Close the capture handle
  pcap_close(handle);

  return EXIT_SUCCESS;
}