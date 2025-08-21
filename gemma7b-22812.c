//Gemma-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in srv_addr, cli_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error opening socket");
    return 1;
  }

  srv_addr.sin_family = AF_INET;
  srv_addr.sin_port = htons(65535);
  srv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    return 1;
  }

  printf("Client connected: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

  while (1) {
    int num_bytes = recv(newsockfd, buffer, 1024, 0);
    if (num_bytes < 0) {
      perror("Error receiving data");
      break;
    }

    printf("Received: %s\n", buffer);

    num_bytes = send(newsockfd, buffer, num_bytes, 0);
    if (num_bytes < 0) {
      perror("Error sending data");
      break;
    }

    if (strcmp(buffer, "quit") == 0) {
      break;
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}