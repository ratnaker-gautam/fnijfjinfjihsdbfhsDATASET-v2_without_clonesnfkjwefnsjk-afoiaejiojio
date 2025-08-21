//Gemma-7B DATASET v1.0 Category: Firewall ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  printf("Server listening on port %d...\n", SERVER_PORT);

  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

  while (1) {
    int nread = read(newsockfd, buffer, 1024);
    if (nread > 0) {
      printf("Client: %s\n", buffer);
    } else if (nread < 0) {
      perror("Error reading");
      exit(1);
    } else if (nread == 0) {
      printf("Client disconnected\n");
      break;
    }

    int nwrite = write(newsockfd, buffer, nread);
    if (nwrite < 0) {
      perror("Error writing");
      exit(1);
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}