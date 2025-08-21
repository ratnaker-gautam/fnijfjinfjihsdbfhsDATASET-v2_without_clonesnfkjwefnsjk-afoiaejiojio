//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAX_PORTS 1024
#define MAX_IP_LENGTH 16
#define PORT_SCAN_TIMEOUT 3

int main(int argc, char *argv[]) {
  int sockfd, port, n, i;
  char *ip_addr;
  struct sockaddr_in serv_addr;
  struct timeval tv;

  if (argc != 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  ip_addr = argv[1];

  // create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error opening socket");
    return 1;
  }

  // set timeout
  tv.tv_sec = PORT_SCAN_TIMEOUT;
  tv.tv_usec = 0;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv, sizeof(tv)) < 0) {
    perror("Error setting timeout");
    return 1;
  }

  // initialize the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(ip_addr);
  serv_addr.sin_port = htons(0);

  // loop through all ports
  for (port = 1; port <= MAX_PORTS; port++) {
    serv_addr.sin_port = htons(port);
    n = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (n < 0) {
      printf("Port %d is closed\n", port);
    } else {
      printf("Port %d is open\n", port);
    }
  }

  return 0;
}