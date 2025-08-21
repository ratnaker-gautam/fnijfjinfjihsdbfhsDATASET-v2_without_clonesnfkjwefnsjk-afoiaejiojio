//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  int bytes_sent, bytes_recv;

  // Initialize socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("Accept failed");
      exit(1);
    }

    // Read data from client
    bytes_recv = recv(client_sock, buffer, 255, 0);
    if (bytes_recv < 0) {
      perror("Recv failed");
      exit(1);
    }

    // Print received message
    printf("Received message: %s\n", buffer);

    // Send response back to client
    strcpy(buffer, "Hello, client!");
    bytes_sent = send(client_sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
      perror("Send failed");
      exit(1);
    }

    // Close connection
    close(client_sock);
  }

  return 0;
}