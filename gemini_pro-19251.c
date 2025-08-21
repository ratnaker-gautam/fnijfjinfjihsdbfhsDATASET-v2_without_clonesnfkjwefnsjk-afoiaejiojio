//GEMINI-pro DATASET v1.0 Category: Networking ; Style: modular
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum buffer size
#define MAX_BUFFER_SIZE 1024

// Define the port number
#define PORT 8080

// Function to create a socket
int create_socket() {
  int sockfd;
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  return sockfd;
}

// Function to bind the socket to the specified port
void bind_socket(int sockfd, struct sockaddr_in *addr) {
  if (bind(sockfd, (struct sockaddr *)addr, sizeof(*addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }
}

// Function to listen for incoming connections
void listen_socket(int sockfd) {
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }
}

// Function to accept incoming connections
int accept_connection(int sockfd) {
  int newsockfd;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  if ((newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }
  return newsockfd;
}

// Function to receive data from the client
int receive_data(int sockfd, char *buffer) {
  int n;
  if ((n = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0)) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  return n;
}

// Function to send data to the client
int send_data(int sockfd, char *buffer) {
  int n;
  if ((n = send(sockfd, buffer, strlen(buffer), 0)) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }
  return n;
}

// Function to close the socket
void close_socket(int sockfd) {
  if (close(sockfd) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }
}

int main() {
  // Create a socket
  int sockfd = create_socket();

  // Bind the socket to the specified port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;
  bind_socket(sockfd, &addr);

  // Listen for incoming connections
  listen_socket(sockfd);

  // Accept incoming connections
  int newsockfd = accept_connection(sockfd);

  // Receive data from the client
  char buffer[MAX_BUFFER_SIZE];
  int n = receive_data(newsockfd, buffer);

  // Send data to the client
  send_data(newsockfd, "Hello world!");

  // Close the socket
  close_socket(newsockfd);
  close_socket(sockfd);

  return 0;
}