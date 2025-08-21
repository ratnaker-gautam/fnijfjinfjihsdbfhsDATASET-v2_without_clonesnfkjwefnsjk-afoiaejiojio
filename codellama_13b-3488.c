//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: light-weight
// socket_example.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set up address information
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(3000);

  // Bind the socket to an address and port
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection
  new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
  if (new_fd == -1) {
    perror("accept");
    exit(1);
  }

  // Read data from the client
  read(new_fd, buffer, 256);
  printf("Client message: %s\n", buffer);

  // Send data to the client
  write(new_fd, "Hello, client!", 14);

  // Close the socket
  close(sockfd);

  return 0;
}