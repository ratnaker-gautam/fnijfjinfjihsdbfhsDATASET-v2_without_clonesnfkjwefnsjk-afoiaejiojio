//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: future-proof
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip_icmp.h>
#include <netinet/ip.h>
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKET_SIZE 65536

typedef struct {
  u_int64_t timestamp;
  u_int32_t source_ip;
  u_int32_t destination_ip;
  u_int16_t source_port;
  u_int16_t destination_port;
  unsigned char protocol;
  unsigned char *data;
  size_t data_len;
} Packet;

static void print_packet(const Packet *packet) {
  printf("Timestamp: %lu\n", packet->timestamp);
  printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)&packet->source_ip));
  printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&packet->destination_ip));
  printf("Source Port: %u\n", packet->source_port);
  printf("Destination Port: %u\n", packet->destination_port);
  printf("Protocol: ");
  switch (packet->protocol) {
    case IPPROTO_ICMP:
      printf("ICMP\n");
      break;
    case IPPROTO_TCP:
      printf("TCP\n");
      break;
    case IPPROTO_UDP:
      printf("UDP\n");
      break;
    default:
      printf("Unknown\n");
      break;
  }
  printf("Data: ");
  for (size_t i = 0; i < packet->data_len; i++) {
    printf("%02x", packet->data[i]);
  }
  printf("\n");
}

static void handle_packet(u_char *userdata, const struct pcap_pkthdr *header, const u_char *data) {
  (void)userdata;

  Packet packet;

  packet.timestamp = header->ts.tv_sec * 1000000 + header->ts.tv_usec;
  packet.source_ip = *(u_int32_t *)data;
  packet.destination_ip = *(u_int32_t *)(data + 4);
  packet.source_port = *(u_int16_t *)(data + 20);
  packet.destination_port = *(u_int16_t *)(data + 22);
  packet.protocol = data[9];
  packet.data = (unsigned char *)(data + header->caplen);
  packet.data_len = header->caplen - (header->len - packet.data_len);

  print_packet(&packet);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char errbuf[PCAP_ERRBUF_SIZE];
  pcap_t *handle = pcap_open_live(argv[1], MAX_PACKET_SIZE, 1, 1000, errbuf);
  if (handle == NULL) {
    printf("Error opening interface: %s\n", errbuf);
    return EXIT_FAILURE;
  }

  pcap_loop(handle, -1, handle_packet, NULL);

  pcap_close(handle);

  return EXIT_SUCCESS;
}