//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFF_SIZE 1024

int main() {
  int sockfd, newsockfd, client_len;
  char buffer[BUFF_SIZE];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("error opening socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("error binding socket");
    exit(1);
  }

  listen(sockfd, 5);
  client_len = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &client_len);
    if (newsockfd < 0) {
      perror("error accepting connection");
      exit(1);
    }

    bzero(buffer, BUFF_SIZE);
    read(newsockfd, buffer, BUFF_SIZE - 1);
    printf("Client: %s\n", buffer);

    bzero(buffer, BUFF_SIZE);
    strcpy(buffer, "Hello World!");
    write(newsockfd, buffer, strlen(buffer));

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}