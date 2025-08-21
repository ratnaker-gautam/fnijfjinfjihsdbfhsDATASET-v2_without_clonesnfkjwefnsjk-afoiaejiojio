//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

void scan_ports(int sock, const char *host) {
  int i, j;
  struct in_addr addr;
  socklen_t addrlen = sizeof(addr);
  char port_str[6];

  for (i = 0; i < PORT_RANGE; i++) {
    if (inet_pton(AF_INET, host, &addr) <= 0) {
      perror("inet_pton");
      exit(1);
    }

    sprintf(port_str, "%d", i);
    if (connect(sock, (struct sockaddr *)&addr, addrlen) == 0) {
      printf("Connected to port %s on %s\n", port_str, host);
      close(sock);
    } else {
      printf("Connection to port %s on %s failed\n", port_str, host);
    }
  }
}

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  if (argc < 2) {
    printf("Usage: %s <host>\n", argv[0]);
    exit(1);
  }

  const char *host = argv[1];
  scan_ports(sock, host);

  close(sock);
  return 0;
}