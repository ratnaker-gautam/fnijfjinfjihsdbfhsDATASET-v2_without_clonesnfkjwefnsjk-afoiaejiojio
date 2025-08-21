//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: active
// C Client Server Application Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define MAX_CLIENTS 10

int main(int argc, char **argv) {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[MAX_BUFFER];
  int i;

  // Create a socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(1);
  }

  // Set the socket options
  int option = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &option, sizeof(option)) < 0) {
    perror("setsockopt failed");
    exit(1);
  }

  // Initialize the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the socket to the address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", ntohs(server_addr.sin_port));

  // Accept incoming connections
  while (1) {
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept failed");
      exit(1);
    }

    // Handle the client request
    printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read from the client
    memset(buffer, 0, MAX_BUFFER);
    read(client_fd, buffer, MAX_BUFFER);
    printf("Client request: %s\n", buffer);

    // Send a response
    sprintf(buffer, "Hello from the server!");
    send(client_fd, buffer, strlen(buffer), 0);

    // Close the client connection
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}