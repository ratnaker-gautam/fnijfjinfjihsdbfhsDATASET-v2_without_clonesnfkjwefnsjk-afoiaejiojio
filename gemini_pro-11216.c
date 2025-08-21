//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

int main() {
  // Initialize variables
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a UDP socket
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(5000);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Send a message to the server
  strcpy(buffer, "Hello, QoS Monitor!");
  n = sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
  if (n == -1) {
    perror("Message sending failed");
    exit(1);
  }

  // Receive a response from the server
  n = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
  if (n == -1) {
    perror("Message receiving failed");
    exit(1);
  }

  // Print the response
  printf("Server response: %s\n", buffer);

  // Close the socket
  close(sockfd);

  // Print a joke
  printf("Did you hear about the QoS monitor that was always late?\n");
  printf("It kept saying, \"I'm just a little bit behind schedule!\"\n");

  return 0;
}