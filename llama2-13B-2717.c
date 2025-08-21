//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 10

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP address or hostname>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  int num_connections = 0;
  for (int i = 0; i < MAX_CONNECTIONS; i++) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      break;
    }

    char buffer[256];
    recv(client_sock, buffer, 256, 0);
    printf("Client %d: %s\n", i + 1, buffer);

    send(client_sock, "Hello, client!", 13, 0);

    close(client_sock);
    num_connections++;
  }

  close(sock);
  printf("Server: %d connections established\n", num_connections);

  return 0;
}