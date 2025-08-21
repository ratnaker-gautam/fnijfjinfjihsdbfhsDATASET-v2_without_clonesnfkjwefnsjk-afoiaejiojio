//GEMINI-pro DATASET v1.0 Category: System administration ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10

int main() {
  int sockfd, newsockfd, client_len;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set up the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, BACKLOG) < 0) {
    perror("ERROR on listen");
    exit(1);
  }

  // Accept incoming connections
  while (1) {
    client_len = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &client_len);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    // Fork a child process to handle the connection
    if (fork() == 0) {
      // Close the original socket in the child process
      close(sockfd);

      // Get the command from the client
      if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
        perror("ERROR reading from socket");
        exit(1);
      }

      // Execute the command
      if (system(buffer) < 0) {
        perror("ERROR executing command");
        exit(1);
      }

      // Send the output of the command back to the client
      if (write(newsockfd, buffer, sizeof(buffer)) < 0) {
        perror("ERROR writing to socket");
        exit(1);
      }

      // Close the socket in the child process
      close(newsockfd);

      // Exit the child process
      exit(0);
    }

    // Close the socket in the parent process
    close(newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}