//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10

int main() {
  int i, sockfd, err, ping_cnt = 0;
  struct sockaddr_in servaddr;
  char ping_message[] = "PING!";

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8888);
  servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

  // Send and receive ping messages
  for (i = 0; i < MAX_PINGS; i++) {
    // Send the ping message
    if (send(sockfd, ping_message, sizeof(ping_message), 0) < 0) {
      perror("Error sending ping message");
      exit(1);
    }

    // Receive the ping message
    char recv_message[256];
    int recv_len = recv(sockfd, recv_message, sizeof(recv_message), 0);

    // Check if the message was received
    if (recv_len > 0) {
      ping_cnt++;
      printf("Ping %d: Received message: %s\n", ping_cnt, recv_message);
    } else {
      perror("Error receiving ping message");
      exit(1);
    }
  }

  // Close the socket
  close(sockfd);

  // Print the number of pings
  printf("Total number of pings: %d\n", ping_cnt);

  return 0;
}