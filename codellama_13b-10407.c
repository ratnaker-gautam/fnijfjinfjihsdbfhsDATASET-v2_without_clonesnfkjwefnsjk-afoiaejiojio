//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
// A TCP/IP Programming Example in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  int sockfd, n;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUF_SIZE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Initialize the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  bzero(&(server_addr.sin_zero), 8);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) < 0) {
    perror("Error listening on socket");
    exit(1);
  }

  printf("Server listening on port %d\n", PORT);

  // Accept incoming connections
  while (1) {
    // Accept the incoming connection
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sockfd < 0) {
      perror("Error accepting connection");
      exit(1);
    }

    // Get the client's IP address and port number
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
    int client_port = ntohs(client_addr.sin_port);

    // Print the client's IP address and port number
    printf("Connection from %s:%d\n", client_ip, client_port);

    // Receive the client's message
    n = read(client_sockfd, buffer, BUF_SIZE);
    if (n < 0) {
      perror("Error reading from socket");
      exit(1);
    }

    // Print the client's message
    printf("Received: %s\n", buffer);

    // Send a response to the client
    n = write(client_sockfd, "Hello, client!", 14);
    if (n < 0) {
      perror("Error writing to socket");
      exit(1);
    }

    // Close the connection
    close(client_sockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}