//Falcon2-11B DATASET v1.0 Category: Networking ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>

#define PORT 8080

int main() {
  int sockfd, len, n;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd < 0) {
    printf("ERROR opening socket\n");
    return -1;
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("ERROR on binding\n");
    return -1;
  }

  listen(sockfd, 5);

  cli_addr.sin_family = AF_INET;
  cli_addr.sin_addr.s_addr = INADDR_ANY;
  cli_addr.sin_port = htons(PORT);

  len = sizeof(cli_addr);
  sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);

  if (sockfd < 0) {
    printf("ERROR on accept\n");
    return -1;
  }

  printf("Connection from: %s\n", inet_ntoa(cli_addr.sin_addr));

  while (1) {
    n = read(sockfd, buffer, sizeof(buffer));

    if (n < 0) {
      printf("ERROR reading from socket\n");
      break;
    }

    buffer[n] = '\0';
    printf("%s\n", buffer);

    n = write(sockfd, buffer, strlen(buffer));

    if (n < 0) {
      printf("ERROR writing to socket\n");
      break;
    }
  }

  close(sockfd);
  return 0;
}