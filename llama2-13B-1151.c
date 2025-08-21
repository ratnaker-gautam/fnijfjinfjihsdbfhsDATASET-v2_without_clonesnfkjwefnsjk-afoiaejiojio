//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(1234); // random port
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  printf("Connected to %s on port %d...\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

  // scan ports
  for (int i = 1; i <= PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("socket failed");
      exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect failed");
      exit(EXIT_FAILURE);
    }

    printf("Port %d is open! (%s)\n", ntohs(client_addr.sin_port), inet_ntoa(client_addr.sin_addr));

    // do something with the open port
    // ...

    close(sock);
  }

  close(sock);
  return 0;
}