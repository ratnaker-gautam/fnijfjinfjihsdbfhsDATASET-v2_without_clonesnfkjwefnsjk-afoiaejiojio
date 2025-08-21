//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: active
/*
 * A unique C TCP/IP programming example program in an active style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define MAX_MSG_SIZE 1024

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[MAX_MSG_SIZE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Initialize server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CONNECTIONS) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d\n", PORT);

  // Accept incoming connections
  while (1) {
    new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &client_len);
    if (new_fd < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    printf("Connection from %s, port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Receive message from client
    memset(buffer, 0, MAX_MSG_SIZE);
    read(new_fd, buffer, MAX_MSG_SIZE);
    printf("Received message from client: %s\n", buffer);

    // Send response to client
    memset(buffer, 0, MAX_MSG_SIZE);
    strcpy(buffer, "Hello, client!");
    write(new_fd, buffer, strlen(buffer));
    printf("Response sent to client: %s\n", buffer);

    // Close the connection
    close(new_fd);
  }

  return 0;
}