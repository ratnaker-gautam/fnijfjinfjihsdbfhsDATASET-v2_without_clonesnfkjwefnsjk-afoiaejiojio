//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 5
#define BUF_SIZE 1024

int main(int argc, char **argv) {
  int sockfd, n, addrlen;
  char buffer[BUF_SIZE];
  struct sockaddr_in serv_addr, cli_addr;
  pid_t pid;

  // Create socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up server address struct
  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(12345);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, MAX_CLIENTS);

  while (1) {
    // Accept a connection from a client
    if ((n = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen)) < 0) {
      perror("accept failed");
      exit(1);
    }

    pid = fork();
    if (pid == 0) {
      // Child process, handle one client at a time
      close(sockfd);
      handle_client(sockfd, cli_addr, addrlen);
      exit(0);
    } else if (pid > 0) {
      // Parent process, handle multiple clients
      close(sockfd);
    }
  }

  return 0;
}

void handle_client(int sockfd, struct sockaddr_in cli_addr, socklen_t addrlen) {
  int n;
  char buffer[BUF_SIZE];
  int i;

  printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

  // Receive message from client
  bzero(buffer, BUF_SIZE);
  n = recv(sockfd, buffer, BUF_SIZE, 0);
  if (n <= 0) {
    printf("Client disconnected\n");
    exit(1);
  }

  // Print message
  printf("%s", buffer);
  for (i = 0; i < n; i++) {
    if (buffer[i] == '\n') {
      buffer[i] = '\0';
      break;
    }
  }

  printf(": %s\n", buffer);

  // Send message to all other connected clients
  for (i = 0; i < MAX_CLIENTS; i++) {
    if (i!= sockfd) {
      n = send(sockfd, buffer, BUF_SIZE, 0);
      if (n <= 0) {
        printf("Client disconnected\n");
        exit(1);
      }
    }
  }
}