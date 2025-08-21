//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1-65535)
#define IP_ADDRESS "192.168.1.100" // IP address to scan

int main(int argc, char *argv[]) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set IP address and port range
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

  // scan ports
  for (port = 1; port < PORT_RANGE; port++) {
    // construct socket address
    server_addr.sin_port = htons(port);

    // connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect failed");
      continue;
    }

    // send request
    send(sock, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n", 256, 0);

    // receive response
    recv(sock, buffer, 256, 0);

    // print response
    printf("Port %d: %s\n", port, buffer);

    // close connection
    close(sock);
  }

  return 0;
}