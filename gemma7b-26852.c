//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

typedef struct {
  char name[20];
  int age;
} User;

User users[10] = {
  {"John Doe", 25},
  {"Jane Doe", 30},
  {"Bob Smith", 40}
};

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  // Bind socket to port
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, 10);

  // Accept client connection
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Receive client message
  recv(newsockfd, buffer, 1024, 0);
  printf("Client: %s\n", buffer);

  // Send response
  sprintf(buffer, "Hello, %s! You are %d years old.", users[0].name, users[0].age);
  send(newsockfd, buffer, strlen(buffer), 0);

  // Close client connection
  close(newsockfd);

  return 0;
}