//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, valread, n;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  listen(sockfd, 3);

  while (1) {
    if ((n = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &valread)) == -1) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Got a connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
      perror("recv failed");
      exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", buffer);

    if (send(sockfd, buffer, sizeof(buffer), 0) == -1) {
      perror("send failed");
      exit(EXIT_FAILURE);
    }

    printf("Sent: %s\n", buffer);

    close(sockfd);
    exit(EXIT_SUCCESS);
  }

  return 0;
}