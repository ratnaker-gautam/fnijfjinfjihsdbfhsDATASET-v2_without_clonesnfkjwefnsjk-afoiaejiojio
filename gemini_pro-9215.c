//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int client_fd, server_fd, opt = 1;
  struct sockaddr_in serv_addr;

  // Create a socket
  if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set socket options to reuse the address
  if (setsockopt(client_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt failed");
    exit(1);
  }

  // Initialize the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(client_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect failed");
    exit(1);
  }

  // Send a message to the server
  char *msg = "Hello from client";
  if (send(client_fd, msg, strlen(msg), 0) < 0) {
    perror("send failed");
    exit(1);
  }

  // Receive a message from the server
  char buff[1024];
  if (recv(client_fd, buff, sizeof(buff), 0) < 0) {
    perror("recv failed");
    exit(1);
  }

  // Print the message received from the server
  printf("%s\n", buff);

  // Close the client socket
  close(client_fd);

  return 0;
}