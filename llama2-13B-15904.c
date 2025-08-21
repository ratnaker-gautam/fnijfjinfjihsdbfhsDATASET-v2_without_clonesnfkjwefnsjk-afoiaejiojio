//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 /* range of ports to scan */
#define IP_ADDRESS "192.168.1.100" /* IP address to scan */

int main() {
  int sock, port, i;
  struct sockaddr_in server_addr;
  char buffer[1024];

  /* create a socket */
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  /* set the IP address and port range to scan */
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT_RANGE);
  inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

  /* init the buffer for the scan results */
  memset(buffer, 0, sizeof(buffer));

  /* iterate over the port range */
  for (port = 1; port <= PORT_RANGE; port++) {
    /* create a socket and connect to the target IP address and port */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect failed");
      continue;
    }

    /* send a SYN packet to the target port */
    send(sock, "SYN", 3, 0);

    /* wait for a response or timeout */
    if (recv(sock, buffer, 1024, 0) < 0) {
      perror("recv failed");
      continue;
    }

    /* check if the response is a SYN-ACK packet */
    if (buffer[0] == 'S' && buffer[1] == 'Y' && buffer[2] == 'N' && buffer[3] == 'A' && buffer[4] == 'K') {
      printf("Port %d is open\n", ntohs(server_addr.sin_port));
    }

    /* close the socket and move on to the next port */
    close(sock);
  }

  return 0;
}