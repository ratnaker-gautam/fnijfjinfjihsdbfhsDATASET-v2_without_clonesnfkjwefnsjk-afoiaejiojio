//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, starting from 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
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
  server_addr.sin_port = htons(0); // listen on all available ports
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr); // IP address of the target host

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    close(sock);
    return 3;
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    close(sock);
    return 4;
  }

  printf("Listening on port %d...\n", server_addr.sin_port);

  for (int i = 0; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
    printf("Connected by %s on port %d\n", client_ip, ntohs(client_addr.sin_port));

    // handle client connection here

    close(client_sock);
  }

  close(sock);
  return 0;
}