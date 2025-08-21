//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: mathematical
// Client-Server Application in Mathematical Style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
  int sock, conn_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  conn_sock = accept(sock, (struct sockaddr*) &client_addr, &client_len);
  if (conn_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client...\n");

  // Read from the client
  read(conn_sock, buffer, 256);
  printf("Client message: %s\n", buffer);

  // Calculate the response
  double sum = 0;
  for (int i = 0; i < strlen(buffer); i++) {
    sum += (double) buffer[i] - '0';
  }

  // Send the response back to the client
  char response[256];
  sprintf(response, "%.2f", sum);
  send(conn_sock, response, strlen(response), 0);

  // Close the connection
  close(conn_sock);

  return 0;
}