//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: active
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>

#define MAX_BYTES_TO_CAPTURE 2048

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  // Get the timestamp of the packet
  struct timeval ts = header->ts;

  // Get the capture length of the packet
  int capture_len = header->caplen;

  // Get the actual length of the packet
  int actual_len = header->len;

  // Get the source IP address of the packet
  struct in_addr src_ip;
  memcpy(&src_ip, packet + 12, 4);

  // Get the destination IP address of the packet
  struct in_addr dst_ip;
  memcpy(&dst_ip, packet + 16, 4);

  // Get the source port of the packet
  u_int16_t src_port = ntohs(*(u_int16_t *)(packet + 20));

  // Get the destination port of the packet
  u_int16_t dst_port = ntohs(*(u_int16_t *)(packet + 22));

  // Get the protocol of the packet
  u_char protocol = *(packet + 9);

  // Print the packet information
  printf("Timestamp: %ld.%ld\n", ts.tv_sec, ts.tv_usec);
  printf("Capture length: %d\n", capture_len);
  printf("Actual length: %d\n", actual_len);
  printf("Source IP: %s\n", inet_ntoa(src_ip));
  printf("Destination IP: %s\n", inet_ntoa(dst_ip));
  printf("Source port: %d\n", src_port);
  printf("Destination port: %d\n", dst_port);
  printf("Protocol: %d\n", protocol);

  // Print the packet data
  for (int i = 0; i < capture_len; i++) {
    printf("%02x ", packet[i]);
  }
  printf("\n\n");
}

int main() {
  // Open the network device for capturing packets
  char *device = pcap_lookupdev(NULL);
  if (device == NULL) {
    fprintf(stderr, "Couldn't find a suitable device to capture packets from\n");
    return -1;
  }

  // Open the pcap session
  pcap_t *handle = pcap_open_live(device, MAX_BYTES_TO_CAPTURE, 1, 100, NULL);
  if (handle == NULL) {
    fprintf(stderr, "Couldn't open the pcap session\n");
    return -1;
  }

  // Set the packet filter
  char *filter = "tcp";
  if (pcap_compile(handle, &filter, NULL, 0, 0) == -1) {
    fprintf(stderr, "Couldn't compile the packet filter\n");
    return -1;
  }

  if (pcap_setfilter(handle, &filter) == -1) {
    fprintf(stderr, "Couldn't set the packet filter\n");
    return -1;
  }

  // Start capturing packets
  pcap_loop(handle, -1, process_packet, NULL);

  // Close the pcap session
  pcap_close(handle);

  return 0;
}