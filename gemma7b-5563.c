//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
  int sockfd;
  struct sockaddr_in servaddr;
  char buf[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));
  if (sockfd < 0)
  {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(5000);
  servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

  // Send a ping message
  buf[0] = 'P';
  buf[1] = 'I';
  buf[2] = 'NG';
  buf[3] = '\0';
  if (sendto(sockfd, buf, 4, 0, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
  {
    perror("Error sending ping message");
    exit(1);
  }

  // Listen for a reply
  memset(buf, 0, 1024);
  if (recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&servaddr, NULL) < 0)
  {
    perror("Error receiving reply");
    exit(1);
  }

  // Print the reply
  printf("Reply from server: %s\n", buf);

  // Close the socket
  close(sockfd);

  return 0;
}