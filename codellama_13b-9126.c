//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[MAX_BUFFER_SIZE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error opening socket");
    return 1;
  }

  // Set the server address and port
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the socket to the address and port
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) < 0) {
    perror("Error listening on socket");
    return 1;
  }

  printf("Server listening on port 8080...\n");

  // Accept incoming connections
  while (1) {
    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_fd < 0) {
      perror("Error accepting connection");
      return 1;
    }

    printf("Connection accepted from %s:%d\n",
           inet_ntop(AF_INET, &client_addr.sin_addr, buffer, MAX_BUFFER_SIZE),
           ntohs(client_addr.sin_port));

    // Receive data from the client
    memset(buffer, 0, MAX_BUFFER_SIZE);
    if (recv(new_fd, buffer, MAX_BUFFER_SIZE, 0) < 0) {
      perror("Error receiving data");
      return 1;
    }

    printf("Received data: %s\n", buffer);

    // Send data back to the client
    if (send(new_fd, buffer, strlen(buffer), 0) < 0) {
      perror("Error sending data");
      return 1;
    }

    printf("Data sent successfully\n");

    // Close the connection
    close(new_fd);
  }

  return 0;
}