//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 32

struct interface {
  char name[IFNAMSIZ];
  struct sockaddr_in addr;
  struct sockaddr_in mask;
};

struct interface interfaces[MAX_INTERFACES];
int num_interfaces;

void get_interfaces() {
  int fd;
  struct ifreq ifr;

  fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (fd < 0) {
    perror("socket");
    exit(1);
  }

  for (num_interfaces = 0; num_interfaces < MAX_INTERFACES; num_interfaces++) {
    snprintf(ifr.ifr_name, IFNAMSIZ, "eth%d", num_interfaces);
    if (ioctl(fd, SIOCGIFADDR, &ifr) < 0) {
      break;
    }
    memcpy(&interfaces[num_interfaces].addr, &ifr.ifr_addr, sizeof(struct sockaddr_in));
    if (ioctl(fd, SIOCGIFNETMASK, &ifr) < 0) {
      break;
    }
    memcpy(&interfaces[num_interfaces].mask, &ifr.ifr_addr, sizeof(struct sockaddr_in));
    strcpy(interfaces[num_interfaces].name, ifr.ifr_name);
  }

  close(fd);
}

void print_interfaces() {
  int i;

  printf("Interfaces:\n");
  for (i = 0; i < num_interfaces; i++) {
    printf("  %s: %s/%s\n", interfaces[i].name, inet_ntoa(interfaces[i].addr.sin_addr), inet_ntoa(interfaces[i].mask.sin_addr));
  }
}

int main() {
  get_interfaces();
  print_interfaces();
  return 0;
}