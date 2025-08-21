//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sfd, cfd;
  struct sockaddr_in addr;
  char buf[4096];
  int nbytes;

  sfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sfd == -1) {
    perror("socket");
    exit(1);
  }

  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  if (listen(sfd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  while (1) {
    cfd = accept(sfd, NULL, NULL);
    if (cfd == -1) {
      perror("accept");
      exit(1);
    }

    while ((nbytes = read(cfd, buf, sizeof(buf))) > 0) {
      write(cfd, buf, nbytes);
    }

    close(cfd);
  }

  close(sfd);

  return 0;
}