//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444
#define MAXSIZE 1024

int main() {
  int sockfd, newsockfd, clilen;
  char buffer[MAXSIZE];
  struct sockaddr_in servaddr, cliaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  clilen = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
  if (newsockfd == -1) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Read data from the client
  memset(buffer, 0, MAXSIZE);
  int n = read(newsockfd, buffer, MAXSIZE - 1);
  if (n == -1) {
    perror("Read failed");
    exit(EXIT_FAILURE);
  }

  // Process the data received from the client
  int sum = 0;
  int num;
  char *ptr = strtok(buffer, " ");
  while (ptr != NULL) {
    num = atoi(ptr);
    sum += num;
    ptr = strtok(NULL, " ");
  }

  // Send the result back to the client
  sprintf(buffer, "%d", sum);
  n = write(newsockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("Write failed");
    exit(EXIT_FAILURE);
  }

  // Close the connection with the client
  close(newsockfd);

  // Close the socket
  close(sockfd);

  return 0;
}