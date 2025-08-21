//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number
#define PORT 8080

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Create a socket
int create_socket(int port) {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
    perror("Error setting socket options");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(port);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("Error binding socket to port");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CLIENTS) == -1) {
    perror("Error listening for incoming connections");
    exit(EXIT_FAILURE);
  }

  return sockfd;
}

// Accept a client connection
int accept_client(int sockfd) {
  struct sockaddr_in addr;
  socklen_t addrlen = sizeof(addr);
  int clientfd = accept(sockfd, (struct sockaddr *)&addr, &addrlen);
  if (clientfd == -1) {
    perror("Error accepting client connection");
    exit(EXIT_FAILURE);
  }

  return clientfd;
}

// Handle a client connection
void handle_client(int clientfd) {
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));

  // Receive data from the client
  int n = recv(clientfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("Error receiving data from client");
    exit(EXIT_FAILURE);
  }

  // Send data to the client
  n = send(clientfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("Error sending data to client");
    exit(EXIT_FAILURE);
  }

  // Close the client connection
  close(clientfd);
}

int main() {
  // Create a socket
  int sockfd = create_socket(PORT);

  // Accept client connections
  while (1) {
    int clientfd = accept_client(sockfd);

    // Handle the client connection
    handle_client(clientfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}