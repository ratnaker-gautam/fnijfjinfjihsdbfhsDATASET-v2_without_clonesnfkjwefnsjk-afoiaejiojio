//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  // Create the server socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(PORT)
  };

  // Bind the socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  int client_fd = accept(server_fd, NULL, NULL);
  if (client_fd < 0) {
    perror("accept failed");
    exit(1);
  }

  // Read data from the client
  char buffer[1024];
  int bytes_read = read(client_fd, buffer, 1024);
  if (bytes_read < 0) {
    perror("read failed");
    exit(1);
  }

  // Print the received message
  printf("Received message: %s\n", buffer);

  // Send a response back to the client
  char *message = "Hello, happy client!";
  int bytes_sent = send(client_fd, message, strlen(message), 0);
  if (bytes_sent < 0) {
    perror("send failed");
    exit(1);
  }

  printf(" Sent message: %s\n", message);

  // Close the client socket
  close(client_fd);

  // Close the server socket
  close(server_fd);

  return 0;
}