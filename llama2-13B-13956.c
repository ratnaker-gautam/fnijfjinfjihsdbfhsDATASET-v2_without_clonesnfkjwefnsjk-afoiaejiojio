//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: shocked
/* Shocked Port Scanner */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Error: Please specify a hostname or IP address to scan\n");
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // default port

  char *host = argv[1];
  inet_pton(AF_INET, host, &server_addr.sin_addr);

  // scan for open ports
  for (int i = 1; i <= PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);

    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket creation failed");
      continue;
    }

    if (connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect failed");
      close(client_sock);
      continue;
    }

    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);
    printf("Port %d is open\n", ntohs(client_addr.sin_port));

    close(client_sock);
  }

  close(sock);
  return 0;
}