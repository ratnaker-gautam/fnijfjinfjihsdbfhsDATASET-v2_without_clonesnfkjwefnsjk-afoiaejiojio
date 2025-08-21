//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080

int main() {
  // Let's get this party started! 🎉
  // Create a socket to listen for incoming connections
  int server_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sock < 0) {
    perror("Socket creation failed!");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed!");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_sock, 3) < 0) {
    perror("Listening failed!");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Loop forever to handle incoming connections
  while (1) {
    // Accept an incoming connection
    int client_sock = accept(server_sock, NULL, NULL);
    if (client_sock < 0) {
      perror("Accept failed!");
      exit(1);
    }

    // Greet the client! 👋
    char greet[] = "Hello, client! 😊";
    send(client_sock, greet, strlen(greet), 0);

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(server_sock);

  return 0;
}