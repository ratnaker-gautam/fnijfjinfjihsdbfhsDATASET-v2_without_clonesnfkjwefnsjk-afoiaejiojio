//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000 // Port number to listen on

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a new socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set the port number and IP address of the server
  portno = PORT;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the port
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept an incoming connection
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Read the message from the client
  memset(buffer, 0, sizeof(buffer));
  int n = read(newsockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Error reading from socket");
    exit(1);
  }

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Write a message back to the client
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "Hello from the server!");
  n = write(newsockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error writing to socket");
    exit(1);
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}