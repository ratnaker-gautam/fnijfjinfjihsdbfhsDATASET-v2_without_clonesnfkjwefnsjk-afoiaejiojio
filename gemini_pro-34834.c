//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define DRONE_PORT 8889
#define DRONE_IP "192.168.1.1"

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);

  // Set the socket to non-blocking mode
  fcntl(sockfd, F_SETFL, O_NONBLOCK);

  // Set the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr(DRONE_IP);
  servaddr.sin_port = htons(DRONE_PORT);

  // Send a message to the drone
  char message[] = "takeoff";
  sendto(sockfd, message, strlen(message), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

  // Receive a message from the drone
  char buffer[1024];
  socklen_t len = sizeof(servaddr);
  recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&servaddr, &len);

  // Print the message from the drone
  printf("%s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}