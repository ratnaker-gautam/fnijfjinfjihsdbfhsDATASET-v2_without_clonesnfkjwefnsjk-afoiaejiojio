//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Create a socket
int create_socket() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }
  return sockfd;
}

// Bind the socket to an address
void bind_socket(int sockfd, struct sockaddr_in *addr) {
  if (bind(sockfd, (struct sockaddr *)addr, sizeof(*addr)) < 0) {
    perror("bind");
    exit(1);
  }
}

// Listen for connections on the socket
void listen_socket(int sockfd) {
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(1);
  }
}

// Accept a connection on the socket
int accept_connection(int sockfd) {
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (newsockfd < 0) {
    perror("accept");
    exit(1);
  }
  return newsockfd;
}

// Send data on the socket
void send_data(int sockfd, char *data, int data_len) {
  if (send(sockfd, data, data_len, 0) < 0) {
    perror("send");
    exit(1);
  }
}

// Receive data on the socket
int receive_data(int sockfd, char *data, int data_len) {
  int n = recv(sockfd, data, data_len, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  return n;
}

// Close the socket
void close_socket(int sockfd) {
  if (close(sockfd) < 0) {
    perror("close");
    exit(1);
  }
}

int main() {
  // Create a socket
  int sockfd = create_socket();

  // Bind the socket to an address
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  bind_socket(sockfd, &addr);

  // Listen for connections on the socket
  listen_socket(sockfd);

  // Accept a connection on the socket
  int newsockfd = accept_connection(sockfd);

  // Send data on the socket
  char *data = "Hello, world!";
  int data_len = strlen(data);
  send_data(newsockfd, data, data_len);

  // Receive data on the socket
  char buffer[256];
  int n = receive_data(newsockfd, buffer, 256);

  // Print the received data
  printf("Received data: %s\n", buffer);

  // Close the socket
  close_socket(newsockfd);
  close_socket(sockfd);

  return 0;
}