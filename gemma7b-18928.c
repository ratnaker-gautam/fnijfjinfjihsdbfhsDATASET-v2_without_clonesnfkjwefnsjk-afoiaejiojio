//Gemma-7B DATASET v1.0 Category: Firewall ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

int main() {
  int sockfd, newsockfd, clientlen, flag = 0;
  char buffer[BUFFER_SIZE];
  struct sockaddr_in server_addr, client_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  while (1) {
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    flag = 0;
    while (!flag) {
      memset(buffer, 0, BUFFER_SIZE);
      read(newsockfd, buffer, BUFFER_SIZE);

      for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] < 0x20 || buffer[i] > 0x7F) {
          flag = 1;
          break;
        }
      }

      if (flag) {
        write(newsockfd, "Error: Invalid data", 20);
      } else {
        write(newsockfd, "Message received", 19);
      }
    }

    close(newsockfd);
  }

  return 0;
}