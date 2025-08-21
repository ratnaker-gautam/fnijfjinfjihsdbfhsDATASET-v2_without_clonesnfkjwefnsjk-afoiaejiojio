//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <netdb.h>

int main() {
  int sockfd, portno, n;
  struct sockaddr_in serv_addr;
  char buf[1024];
  char *message = "This is a medieval message!";

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket creation failed");
    return 1;
  }

  // Resolve the server address and port
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(25);
  if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connection failed");
    return 1;
  }

  // Send the message to the server
  send(sockfd, message, strlen(message), 0);

  // Receive the response from the server
  recv(sockfd, buf, sizeof(buf), 0);

  // Print the response
  printf("%s\n", buf);

  // Close the socket
  close(sockfd);

  return 0;
}