//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 5000

// Define the maximum size of the message buffer
#define MAX_BUFFER_SIZE 1024

// Create a socket
int create_socket() {
  int sockfd;
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }
  return sockfd;
}

// Bind the socket to a port
void bind_socket(int sockfd, int port) {
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Error binding socket to port");
    exit(EXIT_FAILURE);
  }
}

// Listen for incoming connections
void listen_for_connections(int sockfd) {
  if (listen(sockfd, 5) == -1) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }
}

// Accept an incoming connection
int accept_connection(int sockfd) {
  int clientfd;
  clientfd = accept(sockfd, NULL, NULL);
  if (clientfd == -1) {
    perror("Error accepting connection");
    exit(EXIT_FAILURE);
  }
  return clientfd;
}

// Send a message to a client
void send_message(int clientfd, char *message) {
  if (send(clientfd, message, strlen(message), 0) == -1) {
    perror("Error sending message");
    exit(EXIT_FAILURE);
  }
}

// Receive a message from a client
void receive_message(int clientfd, char *buffer) {
  if (recv(clientfd, buffer, MAX_BUFFER_SIZE, 0) == -1) {
    perror("Error receiving message");
    exit(EXIT_FAILURE);
  }
}

// Close a socket
void close_socket(int sockfd) {
  if (close(sockfd) == -1) {
    perror("Error closing socket");
    exit(EXIT_FAILURE);
  }
}

// Main function
int main(int argc, char *argv[]) {
  // Create a socket
  int sockfd = create_socket();

  // Bind the socket to a port
  bind_socket(sockfd, PORT);

  // Listen for incoming connections
  listen_for_connections(sockfd);

  // Accept an incoming connection
  int clientfd = accept_connection(sockfd);

  // Receive a message from the client
  char buffer[MAX_BUFFER_SIZE];
  receive_message(clientfd, buffer);

  // Process the message
  printf("Received message: %s\n", buffer);

  // Send a message to the client
  char *message = "Hello from the server!";
  send_message(clientfd, message);

  // Close the sockets
  close_socket(sockfd);
  close_socket(clientfd);

  return 0;
}