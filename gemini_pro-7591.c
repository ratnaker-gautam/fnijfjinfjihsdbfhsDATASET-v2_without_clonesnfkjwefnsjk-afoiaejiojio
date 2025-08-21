//GEMINI-pro DATASET v1.0 Category: Networking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int main() {
  int sfd, cfd;
  struct sockaddr_un addr;
  char buf[1024];
  int nbytes;

  sfd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (sfd == -1) {
    perror("socket");
    exit(1);
  }

  memset(&addr, 0, sizeof(addr));
  addr.sun_family = AF_UNIX;
  strcpy(addr.sun_path, "/tmp/sock");

  if (bind(sfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  if (listen(sfd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  cfd = accept(sfd, NULL, NULL);
  if (cfd == -1) {
    perror("accept");
    exit(1);
  }

  while ((nbytes = read(cfd, buf, sizeof(buf))) > 0) {
    write(STDOUT_FILENO, buf, nbytes);
  }

  if (nbytes == -1) {
    perror("read");
    exit(1);
  }

  close(cfd);
  close(sfd);

  return 0;
}