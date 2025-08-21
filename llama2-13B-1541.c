//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];

  if (argc < 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 2;
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  for (port = 1; port <= PORT_RANGE; port++) {
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
      break;
    }
  }

  if (port > PORT_RANGE) {
    printf("No open ports found on %s\n", argv[1]);
    return 0;
  }

  printf("Port %d is open on %s\n", port, argv[1]);

  send(sock, "Hello, world!", 13, 0);
  recv(sock, buffer, 256, 0);
  printf("Received message: %s\n", buffer);

  close(sock);

  return 0;
}