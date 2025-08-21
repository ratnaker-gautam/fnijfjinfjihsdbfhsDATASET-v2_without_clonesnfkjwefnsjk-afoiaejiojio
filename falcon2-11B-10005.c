//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: dynamic
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
  struct sockaddr_in server_address;
  int sockfd, bytes_sent, bytes_received, addrlen;
  char buffer[100];

  if (argc!= 2) {
    fprintf(stderr, "Usage: %s <host> \n", argv[0]);
    exit(1);
  }

  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(53);
  server_address.sin_addr.s_addr = inet_addr(argv[1]);

  if (inet_aton(argv[1], &server_address.sin_addr) == 0) {
    fprintf(stderr, "Invalid hostname\n");
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    fprintf(stderr, "Failed to create socket\n");
    exit(1);
  }

  memset(buffer, 0, 100);
  bytes_sent = sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_address, sizeof(server_address));
  if (bytes_sent < 0) {
    fprintf(stderr, "Failed to send message\n");
    exit(1);
  }

  bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
  if (bytes_received < 0) {
    fprintf(stderr, "Failed to receive message\n");
    exit(1);
  }

  printf("Received %d bytes from %s\n", bytes_received, argv[1]);

  return 0;
}