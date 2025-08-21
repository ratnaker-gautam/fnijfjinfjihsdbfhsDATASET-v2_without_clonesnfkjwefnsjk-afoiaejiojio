//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT_80 80
#define PORT_443 443

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT_80);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(1);
  }

  listen(sock, 3);

  printf("Listening on port %d...\n", PORT_80);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);
    printf("Received message from client: %s\n", buffer);

    // Block incoming connections on port 80 and 443
    if (ntohs(server_addr.sin_port) == PORT_80 ||
        ntohs(server_addr.sin_port) == PORT_443) {
      char *message = "Access denied";
      send(client_sock, message, strlen(message), 0);
      close(client_sock);
      continue;
    }

    // Allow all other incoming connections
    char *message = "Welcome to our server!";
    send(client_sock, message, strlen(message), 0);
    close(client_sock);
  }

  close(sock);

  return 0;
}