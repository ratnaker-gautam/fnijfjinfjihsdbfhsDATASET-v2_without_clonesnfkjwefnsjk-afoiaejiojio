//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT_RANGE 1024  // range of ports to scan
#define IP_ADDRESS "192.168.1.100" // IP address to scan

int main(int argc, char *argv[]) {
  int sock, port, i;
  struct sockaddr_in server_addr;
  char buffer[256];

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // set address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // any available port
  inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

  // connect to any available port
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  // send port scan request
  for (port = 1; port < PORT_RANGE; port++) {
    // create packet
    buffer[0] = 0x01; // syn flag
    buffer[1] = 0x00; // ack flag
    buffer[2] = 0x00; // offset
    buffer[3] = 0x00; // reserved
    buffer[4] = 0x00; // window
    buffer[5] = 0x00; // checksum
    buffer[6] = 0x00; // urgent
    buffer[7] = 0x00; // options

    // fill in port number
    buffer[8] = (port & 0xFF00) >> 8;
    buffer[9] = (port & 0x00FF);

    // send packet
    send(sock, buffer, 10, 0);

    // receive response
    recv(sock, buffer, 10, 0);

    // print response
    printf("Port %d is open/closed: %s\n", port, buffer);
  }

  // close socket
  close(sock);

  return 0;
}