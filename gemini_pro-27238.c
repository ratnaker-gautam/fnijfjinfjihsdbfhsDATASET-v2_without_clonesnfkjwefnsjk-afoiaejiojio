//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_HOPS 30
#define MAX_PORTS 100
#define MAX_ADDRS 1000

struct hop {
  struct sockaddr_in addr;
  int hops;
  int ports[MAX_PORTS];
  int num_ports;
};

struct addr {
  struct sockaddr_in addr;
  int hops;
};

int main(int argc, char **argv) {
  int sockfd, num_hops, num_addrs;
  struct hop hops[MAX_HOPS];
  struct addr addrs[MAX_ADDRS];
  struct sockaddr_in addr;
  socklen_t addr_len;
  char buf[1024];
  int i, j, k, l;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <destination IP>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr(argv[1]);
  addr_len = sizeof(addr);

  num_hops = 0;
  num_addrs = 0;

  hops[num_hops].addr = addr;
  hops[num_hops].hops = 0;
  hops[num_hops].num_ports = 0;
  num_hops++;

  while (num_hops > 0) {
    for (i = 0; i < num_hops; i++) {
      for (j = 0; j < hops[i].num_ports; j++) {
        memset(buf, 0, sizeof(buf));
        sprintf(buf, "GET / HTTP/1.0\n\n");
        sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *)&hops[i].addr, addr_len);
      }

      for (j = 0; j < num_addrs; j++) {
        if (addrs[j].addr.sin_addr.s_addr == hops[i].addr.sin_addr.s_addr) {
          break;
        }
      }

      if (j == num_addrs) {
        addrs[num_addrs].addr = hops[i].addr;
        addrs[num_addrs].hops = hops[i].hops;
        num_addrs++;
      } else {
        if (addrs[j].hops > hops[i].hops) {
          addrs[j].hops = hops[i].hops;
        }
      }

      for (j = i + 1; j < num_hops; j++) {
        if (hops[j].addr.sin_addr.s_addr == hops[i].addr.sin_addr.s_addr) {
          for (k = 0; k < hops[j].num_ports; k++) {
            for (l = 0; l < hops[i].num_ports; l++) {
              if (hops[j].ports[k] == hops[i].ports[l]) {
                break;
              }
            }

            if (l == hops[i].num_ports) {
              hops[i].ports[hops[i].num_ports] = hops[j].ports[k];
              hops[i].num_ports++;
            }
          }

          for (k = j; k < num_hops; k++) {
            hops[k] = hops[k + 1];
          }

          num_hops--;
          j--;
        }
      }
    }

    for (i = 0; i < num_hops; i++) {
      hops[i].hops++;
    }
  }

  printf("Network topology:\n");

  for (i = 0; i < num_addrs; i++) {
    printf("%s (%d hops)\n", inet_ntoa(addrs[i].addr.sin_addr), addrs[i].hops);
  }

  close(sockfd);

  return 0;
}