//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in server, cli_server;
  socklen_t clilen;
  char buffer[256];

  // Create a socket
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

  // Bind the socket to the address and port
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

  // Accept an incoming connection
  clilen = sizeof(cli_server);
  cli_sock = accept(sock, (struct sockaddr *)&cli_server, &clilen);
  if (cli_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected from %s...\n", inet_ntoa(cli_server.sin_addr));

  while (1) {
    // Read data from the client
    read(cli_sock, buffer, 256);

    // Handle the client request
    if (strcmp(buffer, "GET /hello") == 0) {
      send(cli_sock, "Hello, world!", 13, 0);
    } else if (strcmp(buffer, "GET /happy") == 0) {
      send(cli_sock, "Happy days are here again!", 22, 0);
    } else {
      send(cli_sock, "Invalid request", 15, 0);
    }

    // Read data from the client again
    read(cli_sock, buffer, 256);

    // Print the client's response
    printf("Client says: %s\n", buffer);
  }

  close(cli_sock);
  close(sock);

  return 0;
}