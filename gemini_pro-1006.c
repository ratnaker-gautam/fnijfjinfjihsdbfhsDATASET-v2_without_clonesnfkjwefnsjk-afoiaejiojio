//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to the port
  struct sockaddr_in sockaddr;
  memset(&sockaddr, 0, sizeof(sockaddr));
  sockaddr.sin_family = AF_INET;
  sockaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  sockaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *) &sockaddr, sizeof(sockaddr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sockfd, 10) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept connections
  while (1) {
    int connfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
    if (connfd == -1) {
      perror("accept");
      continue;
    }

    // Create a child process to handle the connection
    int pid = fork();
    if (pid == -1) {
      perror("fork");
      exit(1);
    }

    if (pid == 0) {
      // Child process
      close(sockfd);
      char buffer[1024];
      while (1) {
        memset(buffer, 0, sizeof(buffer));
        int n = read(connfd, buffer, sizeof(buffer));
        if (n == -1) {
          perror("read");
          exit(1);
        }
        if (n == 0) {
          // Client closed the connection
          break;
        }

        // Execute the command
        char *argv[10];
        int argc = 0;
        char *token = strtok(buffer, " ");
        while (token != NULL) {
          argv[argc++] = token;
          token = strtok(NULL, " ");
        }
        argv[argc] = NULL;

        int status;
        pid_t pid = fork();
        if (pid == 0) {
          // Child process
          execvp(argv[0], argv);
          exit(1);
        } else {
          // Parent process
          waitpid(pid, &status, 0);
        }

        // Send the output back to the client
        char output[1024];
        memset(output, 0, sizeof(output));
        sprintf(output, "%d\n", status);
        n = write(connfd, output, strlen(output));
        if (n == -1) {
          perror("write");
          exit(1);
        }
      }
      close(connfd);
      exit(0);
    } else {
      // Parent process
      close(connfd);
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}