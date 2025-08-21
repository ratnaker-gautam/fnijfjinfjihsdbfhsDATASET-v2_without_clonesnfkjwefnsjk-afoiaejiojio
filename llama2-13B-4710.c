//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr;
  char buffer[256];

  // Set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind socket to address and port
  bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Listen for incoming connections
  listen(sock, 3);

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept incoming connection
    int client_sock = accept(sock, NULL, NULL);

    // Greet client
    printf("Welcome, client %d!%s", client_sock, "");

    // Loop until client closes connection
    while (1) {
      // Read client message
      read(client_sock, buffer, 255);

      // Print client message
      printf("Client says: %s", buffer);

      // Echo client message back
      send(client_sock, buffer, strlen(buffer), 0);

      // Check for client close
      if (buffer[0] == 'Q') {
        break;
      }
    }

    // Close client socket
    close(client_sock);
  }

  return 0;
}