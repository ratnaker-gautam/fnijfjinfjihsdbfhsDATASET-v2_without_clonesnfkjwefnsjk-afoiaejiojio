//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
  int sock, conn_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  int bytes_sent, bytes_received;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (conn_sock < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    bytes_received = read(conn_sock, buffer, 256);
    if (bytes_received < 0) {
      perror("Read failed");
      exit(EXIT_FAILURE);
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    strcpy(buffer, "Hello, client!");
    bytes_sent = send(conn_sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
      perror("Send failed");
      exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(conn_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}