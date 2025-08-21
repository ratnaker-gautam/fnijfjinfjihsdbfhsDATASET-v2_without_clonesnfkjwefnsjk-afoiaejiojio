//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
  int sock, new_sock;
  struct sockaddr_in server, client;
  socklen_t sin_size;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  // Initialize server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8888);

  // Bind the socket to the address
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listen failed");
    exit(1);
  }

  printf("Server listening on port 8888...\n");

  // Accept incoming connections
  sin_size = sizeof(client);
  new_sock = accept(sock, (struct sockaddr *)&client, &sin_size);
  if (new_sock == -1) {
    perror("Accept failed");
    exit(1);
  }

  printf("Connection accepted from %s\n", inet_ntoa(client.sin_addr));

  // Receive and print the incoming message
  while (1) {
    memset(buffer, 0, 256);
    int n = recv(new_sock, buffer, 255, 0);
    if (n <= 0) {
      break;
    }
    printf("Received: %s", buffer);
  }

  // Close the socket
  close(new_sock);
  close(sock);

  return 0;
}