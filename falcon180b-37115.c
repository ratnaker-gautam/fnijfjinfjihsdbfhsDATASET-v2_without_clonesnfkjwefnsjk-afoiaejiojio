//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[BUF_SIZE];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("Error opening socket\n");
    exit(EXIT_FAILURE);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(12345);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("Error binding socket\n");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port 12345...\n");

  listen(sockfd, 5);

  while (1) {
    memset(buffer, 0, BUF_SIZE);
    socklen_t addr_size = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addr_size);

    if (newsockfd < 0) {
      printf("Error accepting connection\n");
      exit(EXIT_FAILURE);
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
      int bytes_received = recv(newsockfd, buffer, BUF_SIZE, 0);

      if (bytes_received == 0) {
        printf("Connection closed by client\n");
        break;
      }

      printf("Received %d bytes: %s\n", bytes_received, buffer);

      if (send(newsockfd, buffer, bytes_received, 0) < 0) {
        printf("Error sending data\n");
        exit(EXIT_FAILURE);
      }
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}