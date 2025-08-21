//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Donald Knuth
/* A C Client Server Application in Donald Knuth style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024

/* The server program */
void server() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[BUFFER_SIZE];

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  /* Bind the socket to a port */
  portno = 5000;
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  /* Listen for connections */
  listen(sockfd, 5);

  /* Accept a connection */
  clilen = sizeof(struct sockaddr_in);
  newsockfd = accept(sockfd, (struct sockaddr *)&clilen, &clilen);
  if (newsockfd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  /* Read and write data */
  while (1) {
    memset(buffer, 0, BUFFER_SIZE);
    int n = read(newsockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }
    printf("Client: %s\n", buffer);

    memset(buffer, 0, BUFFER_SIZE);
    strcpy(buffer, "Hello from server!");
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }
  }

  /* Close the connection */
  close(newsockfd);
  close(sockfd);
}

/* The client program */
void client() {
  int sockfd, portno;
  struct sockaddr_in serv_addr;
  char buffer[BUFFER_SIZE];

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  /* Connect to the server */
  portno = 5000;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    exit(1);
  }

  /* Read and write data */
  while (1) {
    memset(buffer, 0, BUFFER_SIZE);
    strcpy(buffer, "Hello from client!");
    int n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }

    memset(buffer, 0, BUFFER_SIZE);
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }
    printf("Server: %s\n", buffer);
  }

  /* Close the connection */
  close(sockfd);
}

/* Main */
int main() {
  /* Start the server & client in separate processes */
  if (fork() == 0) {
    server();
  } else {
    client();
  }

  return 0;
}