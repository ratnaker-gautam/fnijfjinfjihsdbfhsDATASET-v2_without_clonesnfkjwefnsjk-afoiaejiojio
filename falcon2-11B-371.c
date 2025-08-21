//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: post-apocalyptic
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int sockfd, portno, n;
  struct sockaddr_in serv_addr;
  char buffer[256];
  char *hostname = "127.0.0.1";
  portno = 8080;

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Create an address struct
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(hostname);
  serv_addr.sin_port = htons(portno);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect failed");
    exit(1);
  }

  printf("Connection established!\n");

  // Send data
  n = write(sockfd, "Greetings, fellow survivor!\n", 28);
  if (n < 0) {
    perror("write error");
    exit(1);
  }

  printf("Message sent!\n");

  // Receive data
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read error");
    exit(1);
  }
  printf("Message received: %s\n", buffer);

  // Close the socket
  close(sockfd);
  printf("Connection closed!\n");

  return 0;
}