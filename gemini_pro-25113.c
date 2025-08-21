//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// A happy greeting for our visitors
const char *greeting = "Hello, happy world!";

int main() {
  // Let's create a happy socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed");
    return EXIT_FAILURE;
  }

  // Now, let's set up our happy address.
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8080);
  servaddr.sin_addr.s_addr = INADDR_ANY;

  // Hooray! We're binding our happy socket.
  if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Binding failed");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // All right! We're listening for happy connections.
  if (listen(sockfd, 5) < 0) {
    perror("Listening failed");
    close(sockfd);
    return EXIT_FAILURE;
  }

  printf("Our happy web server is up and running!\n");

  // Let's keep serving happy connections!
  while (1) {
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);

    // Yay! We've got a happy connection.
    int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (connfd < 0) {
      perror("Accept failed");
      continue;
    }

    // Let's send our happy greeting to our happy visitor.
    write(connfd, greeting, strlen(greeting));

    // And don't forget to close our happy connection.
    close(connfd);
  }

  // We're done serving happy connections.
  close(sockfd);

  return EXIT_SUCCESS;
}