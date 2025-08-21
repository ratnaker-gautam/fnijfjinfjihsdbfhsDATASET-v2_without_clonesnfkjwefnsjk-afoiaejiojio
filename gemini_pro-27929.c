//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 5555
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, pid;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buffer[BUFFER_SIZE];
  char *cmds[] = {"up", "down", "left", "right", "forward", "backward", "stop"};

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen(sockfd, 5);

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      exit(1);
    }

    pid = fork();
    if (pid == 0) {
      close(sockfd);

      while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(newsockfd, buffer, BUFFER_SIZE, 0) < 0) {
          perror("recv");
          exit(1);
        }

        int i;
        for (i = 0; i < 7; i++) {
          if (strcmp(buffer, cmds[i]) == 0) {
            printf("Received command: %s\n", buffer);

            // Send the command to the drone
            // ...

            break;
          }
        }

        if (i == 7) {
          printf("Invalid command: %s\n", buffer);
        }
      }
    } else {
      close(newsockfd);
    }
  }

  return 0;
}