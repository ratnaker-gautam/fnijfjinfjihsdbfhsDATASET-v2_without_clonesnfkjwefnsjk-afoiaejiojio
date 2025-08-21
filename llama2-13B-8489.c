//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOSTS 1024    // maximum number of hosts to scan

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <host_ip_address>\n", argv[0]);
    return 1;
  }

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  // set up the address structure
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // listen on all available ports
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // connect to the specified host
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    return 1;
  }

  // set up the port range to scan
  int start_port = 1;
  int end_port = PORT_RANGE;

  // loop through the port range and perform the scan
  for (int port = start_port; port <= end_port; port++) {
    // create a socket for the current port
    int port_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (port_sock < 0) {
      perror("socket creation failed");
      continue;
    }

    // set up the address structure for the current port
    struct sockaddr_in port_addr;
    port_addr.sin_family = AF_INET;
    port_addr.sin_port = htons(port);
    inet_pton(AF_INET, argv[1], &port_addr.sin_addr);

    // connect to the specified port
    if (connect(port_sock, (struct sockaddr *)&port_addr, sizeof(port_addr)) < 0) {
      perror("connect failed");
      close(port_sock);
      continue;
    }

    // perform the scan
    char buffer[1024];
    int bytes_sent = send(port_sock, "Hello, world!", 13, 0);
    int bytes_recv = recv(port_sock, buffer, 1024, 0);
    if (bytes_recv < 0) {
      perror("receive failed");
      close(port_sock);
      continue;
    }

    // print the results
    printf("Port %d is open on %s\n", port, inet_ntoa(port_addr.sin_addr));

    // close the socket
    close(port_sock);
  }

  // close the original socket
  close(sock);

  return 0;
}