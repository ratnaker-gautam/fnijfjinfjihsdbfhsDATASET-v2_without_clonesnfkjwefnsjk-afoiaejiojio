//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: satisfied
#include <pcap.h>
#include <stdio.h>

/* Our callback function that's called for each received packet. */
void packet_handler(u_char *args, const struct pcap_pkthdr *header,
                    const u_char *buffer) {
  static int packet_count = 0;  /* Static for packet count. */
  printf("Packet #%d:\n", ++packet_count);
  printf("Received a packet of length %d\n", header->len);
  /* And now, let's print out the bytes of the IP header. */
  printf("IP Header:\n");
  printf("  Version: %d\n", buffer[0] >> 4);
  printf("  Header Length: %d bytes\n", (buffer[0] & 0x0F) * 4);
  printf("  Type of Service: 0x%02x\n", buffer[1]);
  printf("  Total Length: %d\n", (buffer[2] << 8) | buffer[3]);
  printf("  Identification: %d\n", (buffer[4] << 8) | buffer[5]);
  printf("  Flags: 0x%04x\n", (buffer[6] << 8) | buffer[7]);
  printf("  Fragment Offset: %d\n", (buffer[6] & 0x1F) << 8 | buffer[7]);
  printf("  Time to Live: %d\n", buffer[8]);
  printf("  Protocol: %d\n", buffer[9]);
  printf("  Header Checksum: 0x%04x\n", (buffer[10] << 8) | buffer[11]);
  printf("  Source IP: %d.%d.%d.%d\n", buffer[12], buffer[13],
         buffer[14], buffer[15]);
  printf("  Destination IP: %d.%d.%d.%d\n", buffer[16], buffer[17],
         buffer[18], buffer[19]);
  /* Print out data in hex and ASCII. */
  printf("Data:\n");
  for (int i = 0; i < header->len; i++) {
    printf("%02x ", buffer[i]);
    if ((i % 16 == 0 && i != 0) || i == header->len - 1) printf("\n");
    else if (i % 8 == 0) printf(" ");
    if (buffer[i] >= 32 && buffer[i] <= 126) printf("%c", buffer[i]);
    else
      printf(".");
  }
  printf("\n\n");
}

int main() {
  char *device;               /* The name of our device (e.g. eth0). */
  char *filter_exp;          /* The filter expression. */
  char *errbuf;                /* For error messages. */
  pcap_t *handle;             /* Our pcap session handle. */
  struct bpf_program fp;      /* The compiled filter program. */
  bpf_u_int32 mask;           /* The netmask of our sniffing device. */
  bpf_u_int32 net;            /* The IP address of our sniffing device. */
  int num_packets = 10;       /* The number of packets to capture. */

  /* Get the name of our sniffing device. */
  device = pcap_lookupdev(&errbuf);
  if (device == NULL) {
    printf("Error finding device: %s", errbuf);
    return 1;
  }

  /* Get the netmask and IP address of our sniffing device. */
  if (pcap_lookupnet(device, &net, &mask, &errbuf) == -1) {
    printf("Error getting netmask and IP address: %s\n", errbuf);
    return 1;
  }

  /* Create a pcap session handle. */
  handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
  if (handle == NULL) {
    printf("Error opening device: %s", errbuf);
    return 1;
  }

  /* Compile the filter expression. */
  if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
    printf("Error compiling filter: %s\n", pcap_geterr(handle));
    return 1;
  }

  /* Set the filter. */
  if (pcap_setfilter(handle, &fp) == -1) {
    printf("Error setting filter: %s\n", pcap_geterr(handle));
    return 1;
  }

  /* Capture packets. */
  pcap_loop(handle, num_packets, packet_handler, NULL);

  /* Close the pcap session. */
  pcap_close(handle);

  return 0;
}