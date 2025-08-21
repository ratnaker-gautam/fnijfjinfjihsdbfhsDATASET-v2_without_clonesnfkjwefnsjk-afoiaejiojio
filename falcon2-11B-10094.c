//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: all-encompassing
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

int main() {
  struct sockaddr_in server;
  int sockfd, n, len;
  char buffer[256];
  char ip_address[INET_ADDRSTRLEN];

  // Get the local hostname
  gethostname(server.sin_addr.s_addr, sizeof(server.sin_addr.s_addr));

  // Get the IP address of the host
  server.sin_family = AF_INET;
  server.sin_port = htons(0);
  gethostbyname(server.sin_addr.s_addr, &server);

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("socket");
    return 1;
  }

  // Send a message to the local host
  memset(buffer, 'X', sizeof(buffer));
  n = sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &server, sizeof(server));
  if (n < 0) {
    perror("sendto");
    return 1;
  }

  // Receive a response from the local host
  memset(buffer, 0, sizeof(buffer));
  len = sizeof(buffer);
  n = recvfrom(sockfd, buffer, len, 0, NULL, NULL);
  if (n < 0) {
    perror("recvfrom");
    return 1;
  }

  // Convert the IP address back to a string
  inet_ntoa(server.sin_addr);

  // Print the result
  printf("Local IP address: %s\n", ip_address);

  // Close the socket
  close(sockfd);

  return 0;
}