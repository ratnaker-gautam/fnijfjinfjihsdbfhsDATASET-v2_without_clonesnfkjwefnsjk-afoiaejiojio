//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define BUFSIZE 1024

int main(int argc, char **argv)
{
  int sockfd;
  struct sockaddr_in addr;
  char buf[BUFSIZE];
  int n;

  //create a raw socket
  if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW)) < 0) {
    perror("socket");
    return 1;
  }

  //bind the socket to the interface
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    return 1;
  }

  //start the loop
  while (1) {
    //read the packet
    n = read(sockfd, buf, BUFSIZE);
    if (n < 0) {
      perror("read");
      return 1;
    }

    //parse the packet
    struct ether_header *eth_hdr = (struct ether_header *)buf;
    struct ip *ip_hdr = (struct ip *)(buf + sizeof(struct ether_header));
    struct tcphdr *tcp_hdr = (struct tcphdr *)(buf + sizeof(struct ether_header) + sizeof(struct ip));
    struct udphdr *udp_hdr = (struct udphdr *)(buf + sizeof(struct ether_header) + sizeof(struct ip));

    //print the packet information
    printf("Source MAC: %02X:%02X:%02X:%02X:%02X:%02X\n", eth_hdr->ether_shost[0], eth_hdr->ether_shost[1], eth_hdr->ether_shost[2], eth_hdr->ether_shost[3], eth_hdr->ether_shost[4], eth_hdr->ether_shost[5]);
    printf("Destination MAC: %02X:%02X:%02X:%02X:%02X:%02X\n", eth_hdr->ether_dhost[0], eth_hdr->ether_dhost[1], eth_hdr->ether_dhost[2], eth_hdr->ether_dhost[3], eth_hdr->ether_dhost[4], eth_hdr->ether_dhost[5]);

    if (ip_hdr->ip_p == IPPROTO_TCP) {
      printf("TCP: ");
      printf("Source port: %d\n", ntohs(tcp_hdr->source));
      printf("Destination port: %d\n", ntohs(tcp_hdr->dest));
    } else if (ip_hdr->ip_p == IPPROTO_UDP) {
      printf("UDP: ");
      printf("Source port: %d\n", ntohs(udp_hdr->source));
      printf("Destination port: %d\n", ntohs(udp_hdr->dest));
    }

    printf("Payload: ");
    for (int i = 0; i < n - sizeof(struct ether_header) - sizeof(struct ip) - sizeof(struct tcphdr); i++) {
      printf("%02X ", buf[sizeof(struct ether_header) + sizeof(struct ip) + sizeof(struct tcphdr) + i]);
    }
    printf("\n\n");
  }

  return 0;
}