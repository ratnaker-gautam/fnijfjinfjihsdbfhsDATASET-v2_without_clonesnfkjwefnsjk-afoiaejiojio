//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{
  // Step 1: Create a socket
  int sockfd;
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1)
  {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Step 2: Set up the server address structure
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8080);
  servaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  // Step 3: Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
  {
    perror("connect() failed");
    exit(EXIT_FAILURE);
  }

  // Step 4: Send data to the server
  char buffer[] = "Hello, world!";
  if (send(sockfd, buffer, strlen(buffer), 0) == -1)
  {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Step 5: Receive data from the server
  char recvbuffer[1024];
  int recvlen;
  if ((recvlen = recv(sockfd, recvbuffer, sizeof(recvbuffer), 0)) == -1)
  {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }
  printf("Received from server: %s\n", recvbuffer);

  // Step 6: Close the socket
  close(sockfd);

  return 0;
}