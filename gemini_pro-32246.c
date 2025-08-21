//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Maximum number of clients
#define MAX_CLIENTS 10

// Maximum message length
#define MAX_MESSAGE_LENGTH 1024

// Port number
#define PORT 8080

// Create a socket
int create_socket() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Failed to create socket");
    exit(1);
  }
  return sockfd;
}

// Bind the socket to a port
void bind_socket(int sockfd) {
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Failed to bind socket");
    exit(1);
  }
}

// Listen for incoming connections
void listen_for_connections(int sockfd) {
  if (listen(sockfd, MAX_CLIENTS) < 0) {
    perror("Failed to listen for connections");
    exit(1);
  }
}

// Accept an incoming connection
int accept_connection(int sockfd) {
  struct sockaddr_in cliaddr;
  socklen_t len = sizeof(cliaddr);
  int newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd < 0) {
    perror("Failed to accept connection");
    exit(1);
  }
  return newsockfd;
}

// Send a message to a client
void send_message(int sockfd, char *message) {
  if (send(sockfd, message, strlen(message), 0) < 0) {
    perror("Failed to send message");
    exit(1);
  }
}

// Receive a message from a client
void receive_message(int sockfd, char *message) {
  if (recv(sockfd, message, MAX_MESSAGE_LENGTH, 0) < 0) {
    perror("Failed to receive message");
    exit(1);
  }
}

// Close a socket
void close_socket(int sockfd) {
  if (close(sockfd) < 0) {
    perror("Failed to close socket");
    exit(1);
  }
}

// Main function
int main() {
  // Create a socket
  int sockfd = create_socket();

  // Bind the socket to a port
  bind_socket(sockfd);

  // Listen for incoming connections
  listen_for_connections(sockfd);

  // Accept an incoming connection
  int newsockfd = accept_connection(sockfd);

  // Send a message to the client
  char message[] = "Hello world!";
  send_message(newsockfd, message);

  // Receive a message from the client
  char buffer[MAX_MESSAGE_LENGTH];
  receive_message(newsockfd, buffer);

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Close the sockets
  close_socket(sockfd);
  close_socket(newsockfd);

  return 0;
}