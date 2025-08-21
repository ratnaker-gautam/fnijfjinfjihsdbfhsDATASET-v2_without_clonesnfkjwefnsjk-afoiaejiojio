//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: relaxed
#include <pcap/pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Function to print the data in a packet
void print_packet(const u_char *packet, int length) {
  // Print the packet header
  printf("Packet Header:\n");
  printf("  Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", packet[0], packet[1], packet[2], packet[3], packet[4], packet[5]);
  printf("  Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", packet[6], packet[7], packet[8], packet[9], packet[10], packet[11]);
  printf("  EtherType: %04x\n", ntohs(*(u_short *)(packet + 12)));

  // Check if the packet is an IP packet
  if (ntohs(*(u_short *)(packet + 12)) == 0x0800) {
    // Print the IP header
    printf("\nIP Header:\n");
    printf("  Version: %d\n", packet[14] >> 4);
    printf("  Header Length: %d bytes\n", (packet[14] & 0x0f) * 4);
    printf("  Type of Service: %d\n", packet[15]);
    printf("  Total Length: %d bytes\n", ntohs(*(u_short *)(packet + 16)));
    printf("  Identification: %04x\n", ntohs(*(u_short *)(packet + 18)));
    printf("  Flags: %d\n", packet[20] >> 5);
    printf("  Fragment Offset: %d\n", ntohs(*(u_short *)(packet + 20)) & 0x1fff);
    printf("  Time to Live: %d\n", packet[22]);
    printf("  Protocol: %d\n", packet[23]);
    printf("  Header Checksum: %04x\n", ntohs(*(u_short *)(packet + 24)));
    printf("  Source IP: %s\n", inet_ntoa(*(struct in_addr *)(packet + 26)));
    printf("  Destination IP: %s\n", inet_ntoa(*(struct in_addr *)(packet + 30)));

    // Check if the packet is a TCP packet
    if (packet[23] == 6) {
      // Print the TCP header
      printf("\nTCP Header:\n");
      printf("  Source Port: %d\n", ntohs(*(u_short *)(packet + 34)));
      printf("  Destination Port: %d\n", ntohs(*(u_short *)(packet + 36)));
      printf("  Sequence Number: %u\n", ntohl(*(u_int *)(packet + 38)));
      printf("  Acknowledgement Number: %u\n", ntohl(*(u_int *)(packet + 42)));
      printf("  Data Offset: %d bytes\n", (packet[46] >> 4) * 4);
      printf("  Flags: %d\n", packet[46] & 0x0f);
      printf("  Window Size: %d bytes\n", ntohs(*(u_short *)(packet + 48)));
      printf("  Checksum: %04x\n", ntohs(*(u_short *)(packet + 50)));
      printf("  Urgent Pointer: %d\n", ntohs(*(u_short *)(packet + 52)));

      // Print the TCP payload
      printf("\nTCP Payload: %s\n", packet + (packet[46] >> 4) * 4);
    }
    // Check if the packet is a UDP packet
    else if (packet[23] == 17) {
      // Print the UDP header
      printf("\nUDP Header:\n");
      printf("  Source Port: %d\n", ntohs(*(u_short *)(packet + 34)));
      printf("  Destination Port: %d\n", ntohs(*(u_short *)(packet + 36)));
      printf("  Length: %d bytes\n", ntohs(*(u_short *)(packet + 38)));
      printf("  Checksum: %04x\n", ntohs(*(u_short *)(packet + 40)));

      // Print the UDP payload
      printf("\nUDP Payload: %s\n", packet + 42);
    }
  }
}

// Main function
int main(int argc, char *argv[]) {

  // Check if the user has specified a device to capture packets from
  if (argc != 2) {
    printf("Usage: %s <device>\n", argv[0]);
    return -1;
  }

  // Open the device for capturing packets
  pcap_t *handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, NULL);
  if (handle == NULL) {
    printf("Error opening device: %s\n", pcap_geterr(handle));
    return -1;
  }

  // Start capturing packets
  pcap_loop(handle, -1, print_packet, NULL);

  // Close the device
  pcap_close(handle);

  return 0;
}