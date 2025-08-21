//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_LINE 1024

int main() {
  // Let's start by creating a socket. We'll use UDP for this example.
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Now we need to set up the address of the server we want to connect to.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(1234);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Time to send a message to the server. We'll use a simple "ping" message.
  char *message = "ping";
  int message_len = strlen(message);
  int bytes_sent = sendto(sockfd, message, message_len, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (bytes_sent < 0) {
    perror("sendto");
    close(sockfd);
    exit(EXIT_FAILURE);
  }

  // Let's wait for a response from the server.
  char buffer[MAX_LINE];
  int bytes_received = recvfrom(sockfd, buffer, MAX_LINE, 0, NULL, NULL);
  if (bytes_received < 0) {
    perror("recvfrom");
    close(sockfd);
    exit(EXIT_FAILURE);
  }

  // Great! We received a response. Let's print it out.
  printf("Received response from server: %s\n", buffer);

  // Now we can close the socket and exit the program.
  close(sockfd);
  exit(EXIT_SUCCESS);
}