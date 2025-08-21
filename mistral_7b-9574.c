//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

// *************************************************************************************************
// *                                                                                               *
// *                              The Ballad of Socket & Port                                       *
// *                                                                                               *
// *************************************************************************************************

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[]) {
  int sockfd;
  struct sockaddr_in serv_addr;
  char buffer[BUFFER_SIZE];
  int n;

  // Create socket file descriptor
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }
  printf("\nSocket created successfully\n");

  // Configure settings
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }
  printf("\nConnected to server\n");

  // Begin the dance of data exchange
  while (1) {
    printf("\nEnter message to send to server: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("Error writing to socket");
      exit(EXIT_FAILURE);
    }

    memset(buffer, 0, BUFFER_SIZE);
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n <= 0) {
      perror("Error reading from socket");
      exit(EXIT_FAILURE);
    }

    printf("\nServer replied: %s", buffer);
  }

  close(sockfd);
  printf("\nConnection closed\n");

  return 0;
}
// *************************************************************************************************