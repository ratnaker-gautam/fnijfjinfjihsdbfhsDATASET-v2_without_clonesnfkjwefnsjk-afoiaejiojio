//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
  int client_fd, server_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t addr_len = sizeof(server_addr);
  char buffer[1024];

  // Create a TCP socket
  client_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (client_fd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(client_fd, (struct sockaddr *)&server_addr, addr_len) == -1) {
    perror("connect");
    exit(1);
  }

  // Send a message to the server
  strcpy(buffer, "Hello from the client!");
  if (send(client_fd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a message from the server
  if (recv(client_fd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the message from the server
  printf("Message from the server: %s\n", buffer);

  // Close the socket
  close(client_fd);

  return 0;
}