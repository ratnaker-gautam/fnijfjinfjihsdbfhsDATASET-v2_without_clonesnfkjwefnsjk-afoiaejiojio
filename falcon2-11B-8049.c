//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/time.h>

#define PORT 5000

int main() {
  int server_fd, client_fd, newsockfd, n;
  struct sockaddr_in server_addr, client_addr;
  int addrlen = sizeof(struct sockaddr_in);

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket creation failed");
    return 1;
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  listen(server_fd, 5);
  printf("Waiting for connections...\n");

  while (1) {
    newsockfd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (newsockfd < 0) {
      perror("accept failed");
      return 1;
    }

    printf("Connected with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    char buf[1024];
    n = read(newsockfd, buf, sizeof(buf));
    if (n <= 0) {
      perror("read error");
      return 1;
    }

    printf("Received message: %s\n", buf);
    write(newsockfd, buf, n);
  }

  return 0;
}