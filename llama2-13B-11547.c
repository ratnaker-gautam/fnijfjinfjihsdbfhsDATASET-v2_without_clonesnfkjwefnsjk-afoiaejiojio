//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define IP_ADDRESS "192.168.1.100" // IP address to scan (can be any valid IP)

void scan_ports(int sock) {
  struct sockaddr_in serv_addr;
  socklen_t len = sizeof(serv_addr);
  int port, found = 0;

  // loop through the range of ports
  for (port = 1; port < PORT_RANGE; port++) {
    // create a socket structure with the current port and IP address
    serv_addr.sin_port = htons(port);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);

    // connect to the target IP and port
    if (connect(sock, (struct sockaddr *)&serv_addr, len) == 0) {
      // found a open port!
      found++;
      printf("Port %d is open on %s\n", port, IP_ADDRESS);
    }
  }

  // print the number of open ports found
  printf("Found %d open ports\n", found);
}

int main() {
  int sock;
  struct sockaddr_in serv_addr;
  socklen_t len = sizeof(serv_addr);

  // create a UDP socket
  sock = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set the IP address and port to scan
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(8080);
  serv_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);

  // connect to the target IP and port
  if (connect(sock, (struct sockaddr *)&serv_addr, len) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  // scan the range of ports
  scan_ports(sock);

  // close the socket
  close(sock);

  return 0;
}