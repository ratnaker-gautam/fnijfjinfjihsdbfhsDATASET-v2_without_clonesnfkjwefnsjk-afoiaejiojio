//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);
    printf("Received message: %s\n", buffer);

    // Block any incoming traffic on port 8080
    if (ntohs(server_addr.sin_port) == PORT) {
      printf("Blocking incoming traffic on port %d...\n", PORT);
      while (1) {
        int result = shutdown(client_sock, SHUT_RD);
        if (result < 0) {
          perror("shutdown failed");
          exit(1);
        }
        printf("Incoming traffic blocked\n");
      }
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}