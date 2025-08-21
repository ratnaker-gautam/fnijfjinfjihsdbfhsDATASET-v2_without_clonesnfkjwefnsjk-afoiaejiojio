//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_BUFFER_SIZE];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

  while (1) {
    int bytes_read = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_read > 0) {
      printf("Received: %s\n", buffer);
    } else if (bytes_read == 0) {
      printf("Client disconnected\n");
      break;
    } else {
      perror("Error reading from socket");
      break;
    }

    int bytes_written = write(newsockfd, buffer, bytes_read);
    if (bytes_written < 0) {
      perror("Error writing to socket");
      break;
    }

    printf("Sent: %s\n", buffer);
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}