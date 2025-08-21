//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUF_SIZE];

  // Create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  // Set address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind socket
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sock, 3) == -1) {
    perror("listen");
    exit(1);
  }

  printf("Server started and listening on port %d\n", PORT);

  // Accept incoming connections
  client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (client_sock == -1) {
    perror("accept");
    exit(1);
  }

  printf("Client connected\n");

  // Receive data
  while (1) {
    memset(buffer, 0, BUF_SIZE);
    recv(client_sock, buffer, BUF_SIZE, 0);
    printf("Received: %s\n", buffer);
    send(client_sock, buffer, strlen(buffer), 0);
    if (strcmp(buffer, "exit") == 0) {
      break;
    }
  }

  // Close socket
  close(client_sock);
  close(sock);

  return 0;
}