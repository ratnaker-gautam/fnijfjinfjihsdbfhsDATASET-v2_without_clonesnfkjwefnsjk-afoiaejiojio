//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: shape shifting
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pcap.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

// Signal handler for graceful shutdown
void sigintHandler(int signum) {
  printf("\nReceived SIGINT, terminating...\n");
  exit(0);
}

// Packet capture callback
void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
  // Extract IP header
  struct sockaddr_in src_ip, dst_ip;
  memcpy(&src_ip.sin_addr, packet + 12, sizeof(src_ip.sin_addr));
  memcpy(&dst_ip.sin_addr, packet + 16, sizeof(dst_ip.sin_addr));

  // Extract TCP/UDP header
  u_int16_t src_port, dst_port;
  switch (header->len - 14) {
    case 8:  // TCP
      src_port = ntohs(*((u_int16_t *)(packet + 20)));
      dst_port = ntohs(*((u_int16_t *)(packet + 22)));
      printf("TCP: %s:%u -> %s:%u\n", inet_ntoa(src_ip.sin_addr), src_port, inet_ntoa(dst_ip.sin_addr), dst_port);
      break;
    case 6:  // UDP
      src_port = ntohs(*((u_int16_t *)(packet + 20)));
      dst_port = ntohs(*((u_int16_t *)(packet + 22)));
      printf("UDP: %s:%u -> %s:%u\n", inet_ntoa(src_ip.sin_addr), src_port, inet_ntoa(dst_ip.sin_addr), dst_port);
      break;
    default:  // Unknown protocol
      printf("Unknown protocol\n");
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <interface>\n", argv[0]);
    return 1;
  }

  // Install signal handler
  signal(SIGINT, sigintHandler);

  // Open network interface
  char errbuf[PCAP_ERRBUF_SIZE];
  pcap_t *handle = pcap_open_live(argv[1], 65535, 1, 1000, errbuf);
  if (handle == NULL) {
    printf("pcap_open_live: %s\n", errbuf);
    return 1;
  }

  // Start packet capture loop
  pcap_loop(handle, -1, packetHandler, NULL);

  // Close network interface
  pcap_close(handle);

  return 0;
}