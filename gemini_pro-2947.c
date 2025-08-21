//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: invasive
#include <stdlib.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char* argv[]) {
  int sockfd;
  struct sockaddr_in addr;
  char buf[10000];
  int bytes_read;
  int i;

  sockfd = socket(AF_INET, SOCK_RAW, htons(0x0003));
  if (sockfd < 0) {
    printf("socket() failed\n");
    return -1;
  }

  addr.sin_family = AF_INET;
  addr.sin_port = htons(0);
  addr.sin_addr.s_addr = inet_addr("0.0.0.0");

  if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
    printf("bind() failed\n");
    return -1;
  }

  while (1) {
    bytes_read = recvfrom(sockfd, buf, 10000, 0, NULL, NULL);
    if (bytes_read < 0) {
      printf("recvfrom() failed\n");
      return -1;
    }

    printf("Received %d bytes\n", bytes_read);

    struct ip* iphdr = (struct ip*)buf;
    printf("IP header:\n");
    printf("\tVersion: %d\n", iphdr->ip_v);
    printf("\tHeader length: %d bytes\n", iphdr->ip_hl * 4);
    printf("\tType of service: %d\n", iphdr->ip_tos);
    printf("\tTotal length: %d bytes\n", ntohs(iphdr->ip_len));
    printf("\tIdentification: %d\n", ntohs(iphdr->ip_id));
    printf("\tFlags: %d\n", iphdr->ip_off);
    printf("\tTTL: %d\n", iphdr->ip_ttl);
    printf("\tProtocol: %d\n", iphdr->ip_p);
    printf("\tHeader checksum: %d\n", ntohs(iphdr->ip_sum));
    printf("\tSource address: %s\n", inet_ntoa(iphdr->ip_src));
    printf("\tDestination address: %s\n", inet_ntoa(iphdr->ip_dst));

    switch (iphdr->ip_p) {
      case IPPROTO_TCP:
        struct tcphdr* tcphdr = (struct tcphdr*)(buf + iphdr->ip_hl * 4);
        printf("TCP header:\n");
        printf("\tSource port: %d\n", ntohs(tcphdr->th_sport));
        printf("\tDestination port: %d\n", ntohs(tcphdr->th_dport));
        printf("\tSequence number: %d\n", ntohl(tcphdr->th_seq));
        printf("\tAcknowledgement number: %d\n", ntohl(tcphdr->th_ack));
        printf("\tHeader length: %d bytes\n", tcphdr->th_off * 4);
        printf("\tFlags: %d\n", tcphdr->th_flags);
        printf("\tWindow size: %d\n", ntohs(tcphdr->th_win));
        printf("\tChecksum: %d\n", ntohs(tcphdr->th_sum));
        printf("\tUrgent pointer: %d\n", ntohs(tcphdr->th_urp));
        break;
      case IPPROTO_UDP:
        struct udphdr* udphdr = (struct udphdr*)(buf + iphdr->ip_hl * 4);
        printf("UDP header:\n");
        printf("\tSource port: %d\n", ntohs(udphdr->uh_sport));
        printf("\tDestination port: %d\n", ntohs(udphdr->uh_dport));
        printf("\tLength: %d\n", ntohs(udphdr->uh_ulen));
        printf("\tChecksum: %d\n", ntohs(udphdr->uh_sum));
        break;
      default:
        printf("Unknown protocol\n");
        break;
    }

    printf("\n");

    // Print the data payload
    printf("Data payload:\n");
    for (i = 0; i < bytes_read - iphdr->ip_hl * 4; i++) {
      if (i % 16 == 0) {
        printf("\n");
      }
      printf("%02x ", buf[iphdr->ip_hl * 4 + i]);
    }
    printf("\n");
  }

  close(sockfd);
  return 0;
}