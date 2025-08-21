//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define BUF_SIZE 1024

void handle_client(int client_fd);

int main(int argc, char *argv[]) {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);

  // Create a socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket failed");
    exit(1);
  }

  // Setup server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind failed");
    exit(1);
  }

  // Listen on the socket
  if (listen(server_fd, 3) == -1) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d\n", PORT);

  while (1) {
    // Accept a new client connection
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1) {
      perror("accept failed");
      exit(1);
    }

    // Handle the client connection asynchronously
    handle_client(client_fd);
  }

  return 0;
}

void handle_client(int client_fd) {
  char buffer[BUF_SIZE];
  int bytes_received;

  // Read data from the client
  bytes_received = recv(client_fd, buffer, BUF_SIZE, 0);
  if (bytes_received == -1) {
    perror("recv failed");
    exit(1);
  }

  // Print the received data
  printf("Received %d bytes from client\n", bytes_received);
  printf("Data: %s\n", buffer);

  // Send a response to the client
  char response[] = "Hello, client!";
  if (send(client_fd, response, sizeof(response), 0) == -1) {
    perror("send failed");
    exit(1);
  }

  // Close the client connection
  close(client_fd);
}