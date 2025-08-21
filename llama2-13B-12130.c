//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define HOST_ADDRESS "192.168.1.100" // IP address to scan

// function to scan a port and print the results
void scan_port(int port) {
  int sock, client_sock;
  struct sockaddr_in server_addr;
  char buffer[256];

  // create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return;
  }

  // set address and port of the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = inet_addr(HOST_ADDRESS);

  // connect to the server
  client_sock = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (client_sock < 0) {
    perror("connection failed");
    return;
  }

  // send a request to the server
  send(sock, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n", 32, 0);

  // receive the response from the server
  recv(sock, buffer, 256, 0);

  // print the response
  printf("Response from port %d: %s\n", port, buffer);

  // close the socket
  close(sock);
}

int main() {
  int i, j;

  // initialize the scan range
  for (i = 1; i <= PORT_RANGE; i++) {
    // scan a port and print the results
    scan_port(i);

    // sleep for a bit to avoid overwhelming the server
    usleep(100000);
  }

  return 0;
}