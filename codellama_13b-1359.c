//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000
#define BACKLOG 10

int main() {
  int sockfd, new_sockfd;
  struct sockaddr_in server, client;
  socklen_t sin_size;
  char buffer[256];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    printf("Error: Could not create socket");
    return 1;
  }

  // Set up server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
    printf("Error: Could not bind socket");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sockfd, BACKLOG) == -1) {
    printf("Error: Could not listen on socket");
    return 1;
  }

  printf("Server listening on port %d\n", PORT);

  while (1) {
    // Accept incoming connection
    new_sockfd = accept(sockfd, (struct sockaddr *)&client, &sin_size);
    if (new_sockfd == -1) {
      printf("Error: Could not accept incoming connection");
      return 1;
    }

    // Read message from client
    if (read(new_sockfd, buffer, 255) == -1) {
      printf("Error: Could not read from socket");
      return 1;
    }

    // Print message
    printf("Message received from client: %s\n", buffer);

    // Send response to client
    if (write(new_sockfd, "Hello from the server!", 18) == -1) {
      printf("Error: Could not write to socket");
      return 1;
    }

    // Close socket
    close(new_sockfd);
  }

  return 0;
}