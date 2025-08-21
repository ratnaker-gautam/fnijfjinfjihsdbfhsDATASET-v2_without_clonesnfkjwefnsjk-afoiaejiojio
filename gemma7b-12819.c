//Gemma-7B DATASET v1.0 Category: Networking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  while (1) {
    int num_bytes_read = read(newsockfd, buffer, 1024);
    if (num_bytes_read > 0) {
      printf("Client: %s\n", buffer);
    } else if (num_bytes_read == 0) {
      printf("Client disconnected\n");
      break;
    } else {
      perror("Error reading from socket");
      break;
    }

    char message[1024];
    printf("Server: ");
    fgets(message, 1024, stdin);
    send(newsockfd, message, strlen(message) + 1, 0);
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}