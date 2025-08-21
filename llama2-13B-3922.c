//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: cheerful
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
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client...\n");

  // Send a hello message to the client
  char message[] = "Hello, client!";
  send(client_sock, message, strlen(message), 0);

  // Receive a message from the client
  char buffer[1024];
  recv(client_sock, buffer, 1024, 0);
  printf("Client said: %s\n", buffer);

  // Send a response to the client
  char* message2 = "Hello, client! You said:";
  send(client_sock, message2, strlen(message2), 0);

  // Close the socket
  close(client_sock);

  // Close the listening socket
  close(sock);

  printf("Connection closed.\n");

  return 0;
}