//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: immersive
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>

int main() {
  int sockfd, valread, n, portno, client_addrlen;
  struct sockaddr_in server_addr, client_addr;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Assign server address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(5000);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Bind socket to address and port
  if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);
  client_addrlen = sizeof(client_addr);
  portno = htons(5000);

  while (1) {
    sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addrlen);
    if (sockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    // Receive data from client
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    valread = recvfrom(sockfd, (char *) &server_addr, sizeof(server_addr), 0, (struct sockaddr *) &client_addr, &client_addrlen);
    if (valread < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    // Print received data
    printf("Received data from client: %s\n", inet_ntoa(client_addr.sin_addr));
    printf("Received data from server: %s\n", inet_ntoa(server_addr.sin_addr));
  }

  return 0;
}