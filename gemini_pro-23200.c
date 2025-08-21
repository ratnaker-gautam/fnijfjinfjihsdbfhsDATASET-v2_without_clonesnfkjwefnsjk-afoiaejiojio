//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

// Yes, I know we should use a better web server library, but where's the fun in that?

int main() {
  // Surprise! We're not using a port number, we're just going to bind to all of them!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt");
    close(sockfd);
    return 1;
  }

  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = 0;

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    close(sockfd);
    return 1;
  }

  if (listen(sockfd, 5) < 0) {
    perror("listen");
    close(sockfd);
    return 1;
  }

  // Let's get the actual port number that we're bound to
  socklen_t addrlen = sizeof(addr);
  if (getsockname(sockfd, (struct sockaddr *)&addr, &addrlen) < 0) {
    perror("getsockname");
    close(sockfd);
    return 1;
  }

  // Print it out, because why not?
  printf("Bound to all ports on %s:%d\n", inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));

  // Now let's just sit and wait for connections forever!
  while (1) {
    int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (connfd < 0) {
      perror("accept");
      continue;
    }

    // We're not going to bother with reading the request, we're just going to respond with a surprise!
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>SURPRISE!</h1>";
    send(connfd, response, strlen(response), 0);

    close(connfd);
  }

  close(sockfd);

  return 0;
}