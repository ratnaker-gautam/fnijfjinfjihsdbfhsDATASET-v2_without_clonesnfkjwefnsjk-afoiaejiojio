//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

// Constants
#define BUFFER_SIZE 1024
#define PORT 8080

// Macro to check for errors
#define CHECK(x) if(x < 0) { perror("Error: "); exit(1); }

// Function to set a socket to non-blocking mode
int set_nonblock(int sockfd) {
  int flags = fcntl(sockfd, F_GETFL, 0);
  CHECK(flags);
  return fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);
}

// Function to create a socket
int create_socket() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  CHECK(sockfd);
  return sockfd;
}

// Function to bind a socket to an address
int bind_socket(int sockfd) {
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);
  return bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
}

// Function to listen for connections on a socket
int listen_socket(int sockfd) {
  return listen(sockfd, 5);
}

// Function to accept a connection on a socket
int accept_connection(int sockfd) {
  struct sockaddr_in cliaddr;
  socklen_t len = sizeof(cliaddr);
  return accept(sockfd, (struct sockaddr *)&cliaddr, &len);
}

// Function to send data on a socket
int send_data(int sockfd, char *data, int len) {
  return send(sockfd, data, len, 0);
}

// Function to receive data on a socket
int recv_data(int sockfd, char *buffer, int len) {
  return recv(sockfd, buffer, len, 0);
}

// Function to close a socket
int close_socket(int sockfd) {
  return close(sockfd);
}

// Main function
int main() {
  // Create a socket
  int sockfd = create_socket();
  // Set the socket to non-blocking mode
  CHECK(set_nonblock(sockfd));
  // Bind the socket to an address
  CHECK(bind_socket(sockfd));
  // Listen for connections on the socket
  CHECK(listen_socket(sockfd));

  // Loop forever, accepting and handling connections
  while (1) {
    // Accept a connection on the socket
    int connfd = accept_connection(sockfd);
    if (connfd < 0) {
      // No connection accepted, continue looping
      continue;
    }

    // Send data to the connected client
    char *data = "Hello, world!\n";
    CHECK(send_data(connfd, data, strlen(data)));

    // Receive data from the connected client
    char buffer[BUFFER_SIZE];
    int len = recv_data(connfd, buffer, BUFFER_SIZE);
    if (len > 0) {
      // Data received, print it to the console
      printf("Received data: %s", buffer);
    } else if (len == 0) {
      // Client closed the connection, close the socket
      close_socket(connfd);
    } else {
      // Error receiving data, close the socket
      close_socket(connfd);
    }
  }

  // Close the socket
  CHECK(close_socket(sockfd));

  return 0;
}