//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_INTERFACES 10

struct interface_info {
  char name[IFNAMSIZ];
  char ip_address[INET_ADDRSTRLEN];
  char mac_address[18];
  int signal_level;
};

int main() {
  struct interface_info interfaces[MAX_INTERFACES];
  struct ifreq ifr;
  int sockfd, num_interfaces;

  // Open a socket for network interface ioctl operations.
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return -1;
  }

  // Get the number of network interfaces.
  num_interfaces = 0;
  for (int i = 0; i < MAX_INTERFACES; i++) {
    strcpy(ifr.ifr_name, interfaces[i].name);
    if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) == 0) {
      num_interfaces++;
    }
  }

  // Close the socket.
  close(sockfd);

  // Print the wireless network information.
  for (int i = 0; i < num_interfaces; i++) {
    printf("%s: ", interfaces[i].name);
    printf("IP address: %s\n", interfaces[i].ip_address);
    printf("MAC address: %s\n", interfaces[i].mac_address);
    printf("Signal level: %d dBm\n\n", interfaces[i].signal_level);
  }

  return 0;
}