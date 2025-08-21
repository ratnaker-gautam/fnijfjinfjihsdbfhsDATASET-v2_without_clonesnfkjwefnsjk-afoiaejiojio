//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: beginner-friendly
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PINGS 5

int main() {
  int sockfd, i, j, ping_cnt = 0;
  struct sockaddr_in serv_addr;
  char ping_message[] = "Ping!";
  char recv_message[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(6);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  for (i = 0; i < MAX_PINGS && (j = accept(sockfd, NULL, NULL)) != -1; i++) {
    // Send the ping message
    write(j, ping_message, sizeof(ping_message));

    // Receive the response
    read(j, recv_message, 1024);

    // Print the response
    printf("Received: %s\n", recv_message);

    // Increment the ping count
    ping_cnt++;
  }

  // Close the socket
  close(sockfd);

  // Print the number of pings
  printf("Total pings: %d\n", ping_cnt);

  return 0;
}