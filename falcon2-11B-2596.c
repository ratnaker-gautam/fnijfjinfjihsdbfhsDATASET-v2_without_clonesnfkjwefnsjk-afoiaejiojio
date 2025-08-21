//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_PACKET_SIZE 65535
#define SERVER_PORT 8080

int main(int argc, char* argv[]) {
  if (argc!= 3) {
    fprintf(stderr, "Usage: %s <IP address> <port>\n", argv[0]);
    return 1;
  }

  struct sockaddr_in server_addr;
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  char packet_buffer[MAX_PACKET_SIZE];
  int packet_size = sizeof(packet_buffer);

  while (1) {
    int bytes_read = recv(sockfd, packet_buffer, packet_size, 0);
    if (bytes_read <= 0) {
      break;
    }
    printf("Received packet: %s\n", packet_buffer);
    packet_size = bytes_read;
  }

  close(sockfd);
  return 0;
}