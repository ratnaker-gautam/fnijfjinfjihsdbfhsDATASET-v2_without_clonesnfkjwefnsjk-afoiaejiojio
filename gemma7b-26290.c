//Gemma-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Linus Torvalds
#include <stdio.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>

#define PORT 8888

int main() {
  int sockfd, newsockfd, clientlen, n;
  struct sockaddr_in server_addr, client_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error opening socket");
    return 1;
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  while (1) {
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    char buffer[1024];
    n = read(newsockfd, buffer, 1024);

    if (n < 0) {
      perror("Error reading");
      close(newsockfd);
      continue;
    }

    printf("Received: %s\n", buffer);

    write(newsockfd, buffer, n);

    close(newsockfd);
  }

  return 0;
}