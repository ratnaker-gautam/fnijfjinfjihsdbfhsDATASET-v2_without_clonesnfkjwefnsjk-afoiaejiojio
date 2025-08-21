//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan
#define MAX_HOSTNAME_LEN 50 // maximum length of hostname

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <host_ip>\n", argv[0]);
    return 1;
  }

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 2;
  }

  // set address and port for the connect() call
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(1234); // random port
  inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr); // loopback address

  // connect to the server
  if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect() failed");
    return 3;
  }

  // print the hostname and port of the server
  printf("Connected to %s on port %d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

  // scan for open ports on the host
  for (int i = 1; i <= PORT_RANGE; i++) {
    struct sockaddr_in port_addr;
    memset(&port_addr, 0, sizeof(port_addr));
    port_addr.sin_family = AF_INET;
    port_addr.sin_port = htons(i);
    inet_pton(AF_INET, argv[1], &port_addr.sin_addr);

    // send a SYN packet to the port
    if (send(sock, (void *)&port_addr, sizeof(port_addr), 0) < 0) {
      perror("send() failed");
      continue;
    }

    // receive the response packet
    socklen_t len = sizeof(port_addr);
    recv(sock, (void *)&port_addr, sizeof(port_addr), 0);

    // check if the port is open
    if (port_addr.sin_port == htons(i)) {
      printf("%d is open on %s\n", i, inet_ntoa(port_addr.sin_addr));
    }
  }

  // close the socket
  close(sock);

  return 0;
}