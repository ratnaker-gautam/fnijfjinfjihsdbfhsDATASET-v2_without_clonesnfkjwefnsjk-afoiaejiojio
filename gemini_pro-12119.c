//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>

#define MAX_CONNECTIONS 5
#define BUFFERSIZE 1024

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[BUFFERSIZE];
  struct sockaddr_in serv_addr, cli_addr;
  int n;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Set socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("Error setting socket options");
    return 1;
  }

  // Bind the socket to a port
  portno = 5000;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket to port");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CONNECTIONS) < 0) {
    perror("Error listening for incoming connections");
    return 1;
  }

  // Accept incoming connections
  clilen = sizeof(cli_addr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Error accepting incoming connection");
      continue;
    }

    // Handle the connection
    pid_t childpid = fork();
    if (childpid == 0) {
      close(sockfd);

      // Receive data from the client
      bzero(buffer, BUFFERSIZE);
      n = read(newsockfd, buffer, BUFFERSIZE - 1);
      if (n < 0) {
        perror("Error reading from socket");
        exit(1);
      }

      // Process the data
      printf("Received data from client: %s\n", buffer);

      // Send data to the client
      bzero(buffer, BUFFERSIZE);
      strcpy(buffer, "Hello from the server!");
      n = write(newsockfd, buffer, strlen(buffer));
      if (n < 0) {
        perror("Error writing to socket");
        exit(1);
      }

      close(newsockfd);
      exit(0);
    } else {
      close(newsockfd);
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}