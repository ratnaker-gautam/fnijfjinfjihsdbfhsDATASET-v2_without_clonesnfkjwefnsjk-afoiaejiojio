//Code Llama-13B DATASET v1.0 Category: Networking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[1024];
  int i;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8000);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen on the socket
  if (listen(sock, MAX_CLIENTS) < 0) {
    perror("listen failed");
    exit(1);
  }

  // Accept a client connection
  client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  // Read data from the client
  while ((i = recv(client_sock, buffer, 1024, 0)) > 0) {
    printf("Client sent: %s", buffer);
  }

  // Write data to the client
  sprintf(buffer, "Hello, client!\n");
  send(client_sock, buffer, strlen(buffer), 0);

  // Close the client connection
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}