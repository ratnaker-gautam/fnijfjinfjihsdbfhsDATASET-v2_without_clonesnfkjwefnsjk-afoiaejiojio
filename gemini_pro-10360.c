//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(1);
  }

  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  printf("Waiting for a connection...\n");

  len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd == -1) {
    perror("accept");
    exit(1);
  }

  printf("Connection accepted from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

  while (1) {
    memset(buffer, 0, sizeof(buffer));
    read(newsockfd, buffer, sizeof(buffer));

    if (strcmp(buffer, "exit") == 0) {
      printf("Client has disconnected.\n");
      break;
    }

    printf("Client: %s\n", buffer);

    char *message;

    if (strcmp(buffer, "Hello") == 0) {
      message = "Hello there, handsome!";
    } else if (strcmp(buffer, "How are you?") == 0) {
      message = "I'm doing great, thanks for asking.";
    } else if (strcmp(buffer, "I love you") == 0) {
      message = "I love you too, my darling.";
    } else if (strcmp(buffer, "Will you marry me?") == 0) {
      message = "Yes, my love, I will!";
    } else {
      message = "Sorry, I don't understand.";
    }

    write(newsockfd, message, strlen(message));
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}