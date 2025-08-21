//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define MAX_HOST_LENGTH 64  // maximum length of a hostname

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <host_name>\n", argv[0]);
    return 1;
  }

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 2;
  }

  // set up the hostname and port range
  char *host_name = argv[1];
  int start_port = 1024;
  int end_port = PORT_RANGE;

  // iterate over the port range and perform a connect() on each port
  for (int port = start_port; port <= end_port; port++) {
    // construct the address structure
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    inet_pton(AF_INET, host_name, &address.sin_addr);

    // perform a connect() on the current port and host
    if (connect(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
      // if connect() fails, print an error message
      perror("connect() failed");
      continue;
    }

    // if connect() succeeds, print the host and port
    printf("Host: %s, Port: %d\n", host_name, port);
  }

  // close the socket
  close(sock);

  return 0;
}