//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 5000
#define BUFFER_SIZE 1024

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to an address
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  // Accept a connection
  int newsockfd;
  struct sockaddr_in cli_addr;
  socklen_t clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(EXIT_FAILURE);
  }

  // Create a child process to handle the connection
  pid_t pid = fork();
  if (pid < 0) {
    perror("Error creating child process");
    exit(EXIT_FAILURE);
  }

  if (pid == 0) {
    // Child process
    // Close the listening socket
    close(sockfd);

    // Communicate with the client
    while (1) {
      // Receive a message from the client
      char buffer[BUFFER_SIZE];
      memset(buffer, 0, BUFFER_SIZE);
      int n = read(newsockfd, buffer, BUFFER_SIZE - 1);
      if (n < 0) {
        perror("Error reading from client");
        exit(EXIT_FAILURE);
      }

      // Send a message to the client
      n = write(newsockfd, buffer, strlen(buffer));
      if (n < 0) {
        perror("Error writing to client");
        exit(EXIT_FAILURE);
      }
    }
  } else {
    // Parent process
    // Close the new socket
    close(newsockfd);

    // Wait for the child process to finish
    int status;
    waitpid(pid, &status, 0);
  }

  // Close the listening socket
  close(sockfd);

  return 0;
}