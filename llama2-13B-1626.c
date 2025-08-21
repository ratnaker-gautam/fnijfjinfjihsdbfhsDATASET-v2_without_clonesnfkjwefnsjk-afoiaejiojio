//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main() {
  int sock, cli_sock;
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(PORT)
  };

  // Bind address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept incoming connection
    cli_sock = accept(sock, NULL, NULL);
    if (cli_sock < 0) {
      perror("accept failed");
      continue;
    }

    // Read message from client
    char buffer[BUFFER_SIZE];
    read(cli_sock, buffer, BUFFER_SIZE);
    printf("Received message from client: %s\n", buffer);

    // Process message and send response
    char* message = "Hello, client!";
    send(cli_sock, message, strlen(message), 0);

    // Close connection
    close(cli_sock);
  }

  close(sock);
  return 0;
}