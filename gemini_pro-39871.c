//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Create a socket
int create_socket() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  return sockfd;
}

// Bind the socket to an address and port
void bind_socket(int sockfd, struct sockaddr_in *addr, int addrlen) {
  if (bind(sockfd, (struct sockaddr *)addr, addrlen) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }
}

// Listen for incoming connections
void listen_socket(int sockfd, int backlog) {
  if (listen(sockfd, backlog) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }
}

// Accept an incoming connection
int accept_connection(int sockfd) {
  int connfd = accept(sockfd, NULL, NULL);
  if (connfd == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }
  return connfd;
}

// Send data to a client
void send_data(int sockfd, const char *data, int len) {
  int sent = send(sockfd, data, len, 0);
  if (sent == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }
}

// Receive data from a client
int receive_data(int sockfd, char *buf, int len) {
  int received = recv(sockfd, buf, len, 0);
  if (received == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  return received;
}

// Handle a client connection
void handle_client(int connfd) {
  char buf[1024];
  int received = receive_data(connfd, buf, sizeof(buf));
  if (received > 0) {
    // Process the data
    printf("Received: %s", buf);
    // Send a response
    const char *response = "Hello from the server!\n";
    send_data(connfd, response, strlen(response));
  }
  close(connfd);
}

int main() {
  // Create a socket
  int sockfd = create_socket();

  // Bind the socket to an address and port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  int addrlen = sizeof(addr);
  bind_socket(sockfd, &addr, addrlen);

  // Listen for incoming connections
  listen_socket(sockfd, 5);

  // Main loop
  while (1) {
    // Accept an incoming connection
    int connfd = accept_connection(sockfd);
    // Handle the client connection
    handle_client(connfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}