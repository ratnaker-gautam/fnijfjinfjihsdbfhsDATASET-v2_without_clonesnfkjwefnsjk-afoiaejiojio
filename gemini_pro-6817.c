//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DRONE_PORT 5556
#define DRONE_IP "192.168.1.1"
#define DRONE_CMD_SIZE 100

int main() {
  // Create a socket for communication with the drone
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Set the socket to non-blocking mode
  fcntl(sockfd, F_SETFL, O_NONBLOCK);

  // Set up the drone's IP address and port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(DRONE_PORT);
  addr.sin_addr.s_addr = inet_addr(DRONE_IP);

  // Get the user's input
  char cmd[DRONE_CMD_SIZE];
  while (1) {
    printf("> ");
    fgets(cmd, DRONE_CMD_SIZE, stdin);

    // Send the command to the drone
    sendto(sockfd, cmd, strlen(cmd), 0, (struct sockaddr *)&addr, sizeof(addr));

    // Wait for a response from the drone
    char buf[DRONE_CMD_SIZE];
    int n = recvfrom(sockfd, buf, DRONE_CMD_SIZE, 0, NULL, NULL);
    if (n > 0) {
      // Print the response from the drone
      printf("%s", buf);
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}