//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

int main() {
  int sockfd, newsockfd;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(5000);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Bind failed");
    exit(1);
  }

  if (listen(sockfd, 5) < 0) {
    perror("Listen failed");
    exit(1);
  }

  while (1) {
    clilen = sizeof(cli_addr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
      perror("Accept failed");
      exit(1);
    }

    if (fork() == 0) {
      close(sockfd);
      while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
          perror("Read failed");
          exit(1);
        }

        if (strcmp(buffer, "exit") == 0) {
          break;
        }

        printf("Client: %s\n", buffer);
        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "Server: Hello World!");
        if (write(newsockfd, buffer, sizeof(buffer)) < 0) {
          perror("Write failed");
          exit(1);
        }
      }
      close(newsockfd);
      exit(0);
    } else {
      close(newsockfd);
    }
  }

  return 0;
}