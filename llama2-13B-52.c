//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int server_fd, client_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in server_addr, client_addr;
  char buffer[256];

  // Create the server socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the server socket
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
      perror("Accept failed");
      continue;
    }

    // Greet the client
    printf("Welcome, client %s!%s", inet_ntoa(client_addr.sin_addr),
           (client_addr.sin_port == 0) ? " Connecting from wild" : "");

    // Read and handle client messages
    while (1) {
      recv(client_fd, buffer, 256, 0);
      if (buffer[0] == '\0') {
        break;
      }
      printf("Client: %s%s", buffer, (buffer[strcspn(buffer, "\n")] == '\0') ? "" : "\n");
      send(client_fd, "You said: ", 13, 0);
    }

    // Close the client socket
    close(client_fd);
  }

  return 0;
}