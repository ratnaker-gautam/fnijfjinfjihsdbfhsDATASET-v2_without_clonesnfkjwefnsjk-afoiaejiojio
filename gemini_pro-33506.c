//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

// I'm a server program that listens for incoming connections and sends back a simple message.
int main() {
  // Create a TCP socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to a specific address and port.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections.
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection.
  int client_sockfd;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_sockfd == -1) {
    perror("accept");
    exit(1);
  }

  // Send a simple message to the client.
  const char *message = "Hello, world!\n";
  if (send(client_sockfd, message, strlen(message), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Close the client socket.
  close(client_sockfd);

  // Close the server socket.
  close(sockfd);

  return 0;
}