//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define BUFFER_SIZE 1024

int main(void) {
  int sockfd, client_sockfd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];
  int num_clients = 0;

  // Create the server socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the server socket to the address and port
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sockfd < 0) {
      perror("accept failed");
      continue;
    }

    // Handle the client connection
    printf("Client connected from IP address %s and port %d...\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read data from the client
    read(client_sockfd, buffer, BUFFER_SIZE);
    printf("Received message from client: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(client_sockfd, message, strlen(message), 0);

    // Close the client socket
    close(client_sockfd);

    // Increment the number of clients
    num_clients++;

    // Check if the maximum number of clients has been reached
    if (num_clients >= MAX_CLIENT_CONNECTIONS) {
      printf("Maximum number of clients reached (%d). Closing excess connections...\n",
             MAX_CLIENT_CONNECTIONS);
      while (num_clients > MAX_CLIENT_CONNECTIONS) {
        close(client_sockfd);
        num_clients--;
      }
    }
  }

  return 0;
}