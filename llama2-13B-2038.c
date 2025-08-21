//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 80

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  listen(sock, 3);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("Accept failed");
      exit(1);
    }

    // Allow incoming traffic on port 80
    if (ntohs(client_sock) == PORT) {
      char buffer[1024];
      recv(client_sock, buffer, 1024, 0);
      printf("Received message from client: %s\n", buffer);
    } else {
      close(client_sock);
      printf("Blocking incoming traffic on all other ports\n");
    }
  }

  close(sock);
  return 0;
}