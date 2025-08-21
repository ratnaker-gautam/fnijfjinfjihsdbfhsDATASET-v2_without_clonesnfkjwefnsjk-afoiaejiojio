//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  /* Create a TCP socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR creating socket");
    exit(1);
  }

  /* Set the server address */
  bzero((char *) &serv_addr, sizeof(serv_addr));
  portno = 5000;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  /* Bind the socket to the server address */
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR binding socket");
    exit(1);
  }

  /* Listen for incoming connections */
  if (listen(sockfd, 5) < 0) {
    perror("ERROR listening");
    exit(1);
  }

  /* Accept an incoming connection */
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("ERROR accepting connection");
    exit(1);
  }

  /* Read and write data to/from the client */
  while (1) {
    bzero(buffer, 256);
    int n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    if (strcmp(buffer, "exit\n") == 0) {
      break;
    }

    printf("Received: %s", buffer);

    bzero(buffer, 256);
    strcpy(buffer, "Hello from the server!\n");
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }
  }

  /* Close the sockets */
  close(newsockfd);
  close(sockfd);
}