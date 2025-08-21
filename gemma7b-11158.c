//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define MAX_PINGS 10

int main() {
  int i, sockfd, bytes_sent, bytes_received, ping_status;
  char ping_message[] = "Ping!";
  struct sockaddr_in serv_addr;

  for (i = 0; i < MAX_PINGS; i++) {
    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
    if (sockfd < 0) {
      perror("Error creating socket");
      exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "192.168.1.1", &serv_addr.sin_addr);

    // Send the ping message
    bytes_sent = sendto(sockfd, ping_message, sizeof(ping_message), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (bytes_sent < 0) {
      perror("Error sending ping message");
      close(sockfd);
      exit(1);
    }

    // Receive the ping reply
    bytes_received = recvfrom(sockfd, ping_message, sizeof(ping_message), 0, (struct sockaddr *)&serv_addr, NULL);
    if (bytes_received < 0) {
      perror("Error receiving ping reply");
      close(sockfd);
      exit(1);
    }

    // Print the ping reply
    printf("Ping reply: %s\n", ping_message);

    // Close the socket
    close(sockfd);
  }

  return 0;
}