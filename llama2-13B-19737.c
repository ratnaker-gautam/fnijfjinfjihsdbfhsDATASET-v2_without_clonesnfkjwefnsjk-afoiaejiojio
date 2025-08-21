//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Error listening for incoming connections");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("Error accepting incoming connection");
    exit(1);
  }

  // Send a happy message to the client
  char message[] = "Hello, happy client! 😊";
  send(client_sock, message, strlen(message), 0);

  // Receive a message from the client
  char buffer[1024];
  recv(client_sock, buffer, 1024, 0);

  // Print the received message
  printf("Received message from client: %s\n", buffer);

  // Close the socket
  close(client_sock);

  return 0;
}