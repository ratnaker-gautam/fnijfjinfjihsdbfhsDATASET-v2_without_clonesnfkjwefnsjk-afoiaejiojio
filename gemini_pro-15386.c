//GEMINI-pro DATASET v1.0 Category: System administration ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

void handle_connection(int sockfd) {
  char buffer[1024];
  int n;

  while (1) {
    n = read(sockfd, buffer, sizeof(buffer));
    if (n <= 0) {
      break;
    }

    // Process the data in the buffer
    // ...

    // Send a response back to the client
    write(sockfd, "OK", 2);
  }

  close(sockfd);
}

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  struct sockaddr_in serv_addr, cli_addr;

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set the socket options
  bzero((char *) &serv_addr, sizeof(serv_addr));
  portno = PORT;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Accept incoming connections
  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    // Create a new thread to handle the connection
    pthread_t thread;
    pthread_create(&thread, NULL, (void *) handle_connection, (void *) newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}