//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOSTS 1000   // maximum number of hosts to scan

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <host_ip_address>\n", argv[0]);
    return 1;
  }

  // initialize the socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  // set up the address structure
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // default port 80
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // set up the connection
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    return 1;
  }

  // scan for open ports
  int i = 0;
  for (i = 1; i <= PORT_RANGE; i++) {
    // create a new socket for each port
    int port_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (port_sock < 0) {
      perror("socket failed");
      continue;
    }

    // bind the socket to the port
    struct sockaddr_in port_addr;
    port_addr.sin_family = AF_INET;
    port_addr.sin_port = htons(i);
    inet_pton(AF_INET, argv[1], &port_addr.sin_addr);
    if (bind(port_sock, (struct sockaddr *)&port_addr, sizeof(port_addr)) < 0) {
      perror("bind failed");
      close(port_sock);
      continue;
    }

    // listen for incoming connections
    if (listen(port_sock, 3) < 0) {
      perror("listen failed");
      close(port_sock);
      continue;
    }

    // print the open port
    printf("Port %d is open\n", i);

    // close the socket
    close(port_sock);
  }

  // close the main socket
  close(sock);

  return 0;
}