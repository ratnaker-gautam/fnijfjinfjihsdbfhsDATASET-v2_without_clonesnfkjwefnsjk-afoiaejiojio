//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_INTERFACES 16

int main() {
  struct ifreq ifreq[MAX_INTERFACES];
  struct sockaddr_in *addr;
  char buf[1024];
  int s, i, num_interfaces;

  // Get a socket
  s = socket(AF_INET, SOCK_DGRAM, 0);
  if (s < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Get the list of interfaces
  num_interfaces = ioctl(s, SIOCGIFCONF, &ifreq);
  if (num_interfaces < 0) {
    perror("ioctl");
    exit(EXIT_FAILURE);
  }

  // Iterate over the interfaces
  for (i = 0; i < num_interfaces; i++) {
    // Get the interface name
    strncpy(buf, ifreq[i].ifr_name, sizeof(buf));

    // Get the IP address
    addr = (struct sockaddr_in *) &ifreq[i].ifr_addr;
    inet_ntop(AF_INET, &addr->sin_addr, buf, sizeof(buf));

    // Print the interface and IP address
    printf("%s: %s\n", buf, inet_ntoa(addr->sin_addr));
  }

  // Close the socket
  close(s);

  return EXIT_SUCCESS;
}