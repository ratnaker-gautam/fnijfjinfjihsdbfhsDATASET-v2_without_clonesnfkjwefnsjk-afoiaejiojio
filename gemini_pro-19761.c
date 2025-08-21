//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: distributed
// IMAP client in a distributed style:
// - master process listens for new connections and forks a new process for each connection
// - child processes handle the IMAP protocol with a single connection
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 143

void handle_connection(int sockfd) {
  // IMAP protocol handling code goes here
}

int main() {
  int master_sockfd, new_sockfd, childpid;
  struct sockaddr_in servaddr, cliaddr;
  socklen_t clilen;

  // Create a TCP socket
  if ((master_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(master_sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(master_sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(master_sockfd, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept new connections
    clilen = sizeof(cliaddr);
    if ((new_sockfd = accept(master_sockfd, (struct sockaddr *)&cliaddr, &clilen)) < 0) {
      perror("accept");
      continue;
    }

    // Fork a new process to handle the connection
    if ((childpid = fork()) < 0) {
      perror("fork");
      continue;
    }

    if (childpid == 0) {
      // Child process
      close(master_sockfd);
      handle_connection(new_sockfd);
      exit(EXIT_SUCCESS);
    } else {
      // Parent process
      close(new_sockfd);
    }
  }

  return EXIT_SUCCESS;
}