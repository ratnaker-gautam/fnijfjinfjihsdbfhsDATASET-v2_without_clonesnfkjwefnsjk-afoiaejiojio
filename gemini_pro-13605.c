//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_HOSTS 100
#define MAX_INTERFACES 10

struct host {
  char name[128];
  char ip_address[16];
  char mac_address[18];
  int num_interfaces;
  char interfaces[MAX_INTERFACES][16];
};

struct network {
  int num_hosts;
  struct host hosts[MAX_HOSTS];
};

void print_network(struct network *network) {
  for (int i = 0; i < network->num_hosts; i++) {
    printf("Host: %s\n", network->hosts[i].name);
    printf("IP Address: %s\n", network->hosts[i].ip_address);
    printf("MAC Address: %s\n", network->hosts[i].mac_address);
    printf("Interfaces:\n");
    for (int j = 0; j < network->hosts[i].num_interfaces; j++) {
      printf("  %s\n", network->hosts[i].interfaces[j]);
    }
    printf("\n");
  }
}

int main() {
  struct network network;
  network.num_hosts = 0;

  // Add your hosts here
  struct host host1;
  strcpy(host1.name, "Host 1");
  strcpy(host1.ip_address, "192.168.1.100");
  strcpy(host1.mac_address, "00:11:22:33:44:55");
  host1.num_interfaces = 1;
  strcpy(host1.interfaces[0], "eth0");
  network.hosts[network.num_hosts++] = host1;

  struct host host2;
  strcpy(host2.name, "Host 2");
  strcpy(host2.ip_address, "192.168.1.101");
  strcpy(host2.mac_address, "00:11:22:33:44:56");
  host2.num_interfaces = 1;
  strcpy(host2.interfaces[0], "eth1");
  network.hosts[network.num_hosts++] = host2;

  print_network(&network);

  return 0;
}