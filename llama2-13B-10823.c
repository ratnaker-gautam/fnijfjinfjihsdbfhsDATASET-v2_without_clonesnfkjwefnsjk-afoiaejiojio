//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)

int main(int argc, char *argv[]) {
  int sock, port, i, len;
  struct sockaddr_in server_addr;
  char buffer[256];

  // check for invalid usage
  if (argc < 2) {
    printf("Usage: %s <target_ip_address>\n", argv[0]);
    return 1;
  }

  // create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 2;
  }

  // set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // any available port
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // connect to the target host
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    return 3;
  }

  // send a SYN packet to the target host to initiate the scan
  send(sock, "SYN", 3, 0);

  // enter the scan loop
  for (port = 1; port < PORT_RANGE; port++) {
    // create a packet with the current port number
    // and send it to the target host
    server_addr.sin_port = htons(port);
    send(sock, &server_addr, sizeof(server_addr), 0);

    // receive the response from the target host
    recv(sock, buffer, 256, 0);

    // check if the port is open
    if (ntohs(buffer) == port) {
      // print the open port and IP address
      printf("Port %d is open on %s\n", port, inet_ntoa(server_addr.sin_addr));
    }
  }

  // close the socket
  close(sock);

  return 0;
}