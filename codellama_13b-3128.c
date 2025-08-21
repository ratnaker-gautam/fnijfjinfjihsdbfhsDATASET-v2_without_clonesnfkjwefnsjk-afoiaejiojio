//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: expert-level
// TCP/IP Programming Example
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char **argv) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUF_SIZE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address and port
  bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));

  // Listen for incoming connections
  listen(sockfd, 3);

  while (1) {
    // Accept an incoming connection
    new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &client_len);

    // Read the incoming message
    recv(new_fd, buffer, BUF_SIZE, 0);

    // Print the incoming message
    printf("Received: %s\n", buffer);

    // Send a response
    send(new_fd, "Thank you for connecting!\n", 21, 0);

    // Close the connection
    close(new_fd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}