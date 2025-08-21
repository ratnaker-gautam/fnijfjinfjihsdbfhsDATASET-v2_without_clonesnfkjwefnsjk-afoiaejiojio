//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_SIZE 1024
#define MAX_HOSTS 256

int isNodePresent(struct sockaddr_in *addr, struct sockaddr_in *hosts, int numHosts) {
  for (int i = 0; i < numHosts; i++) {
    if (addr->sin_addr.s_addr == hosts[i].sin_addr.s_addr) {
      return 1;
    }
  }
  return 0;
}

void pingHost(struct sockaddr_in *addr) {
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  struct timeval timeout;
  timeout.tv_sec = 1;
  timeout.tv_usec = 0;

  setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

  if (sendto(sockfd, NULL, 0, 0, (struct sockaddr *)addr, sizeof(*addr)) < 0) {
    perror("sendto");
    exit(1);
  }

  char recvbuf[MAX_SIZE];
  socklen_t recvlen = sizeof(recvbuf);

  if (recvfrom(sockfd, recvbuf, MAX_SIZE, 0, (struct sockaddr *)addr, &recvlen) < 0) {
    close(sockfd);
    return;
  }

  close(sockfd);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <network address>\n", argv[0]);
    exit(1);
  }

  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(80);
  addr.sin_addr.s_addr = inet_addr(argv[1]);

  struct sockaddr_in hosts[MAX_HOSTS];
  int numHosts = 0;

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    exit(1);
  }

  char recvbuf[MAX_SIZE];
  while (1) {
    memset(recvbuf, 0, MAX_SIZE);
    if (recv(sockfd, recvbuf, MAX_SIZE, 0) <= 0) {
      break;
    }

    int numAddr = atoi(recvbuf);
    for (int i = 0; i < numAddr; i++) {
      memset(recvbuf, 0, MAX_SIZE);
      if (recv(sockfd, recvbuf, MAX_SIZE, 0) <= 0) {
        break;
      }

      struct sockaddr_in host;
      host.sin_family = AF_INET;
      host.sin_port = htons(80);
      host.sin_addr.s_addr = inet_addr(recvbuf);

      if (!isNodePresent(&host, hosts, numHosts)) {
        printf("Found new host: %s\n", recvbuf);
        hosts[numHosts++] = host;
        pingHost(&host);
      }
    }
  }

  close(sockfd);

  return 0;
}