//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int server_sockfd, client_sockfd, client_len;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  // Create a server socket
  server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  while (1) {
    client_len = sizeof(client_addr);
    client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Fork a child process to handle the client connection
    if (fork() == 0) {
      close(server_sockfd);

      // Receive messages from the client
      while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(client_sockfd, buffer, sizeof(buffer), 0) < 0) {
          perror("Error receiving message");
          break;
        }

        // Print the message received from the client
        printf("Client: %s\n", buffer);

        // Send a message back to the client
        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "Hello from the server!");
        if (send(client_sockfd, buffer, strlen(buffer), 0) < 0) {
          perror("Error sending message");
          break;
        }
      }

      close(client_sockfd);
      exit(EXIT_SUCCESS);
    }

    // Close the client socket in the parent process
    close(client_sockfd);
  }

  // Close the server socket
  close(server_sockfd);

  return 0;
}