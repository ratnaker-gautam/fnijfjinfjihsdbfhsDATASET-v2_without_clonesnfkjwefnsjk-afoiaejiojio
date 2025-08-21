//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: satisfied
// Building a FTP Client example program in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 21

int main(int argc, char *argv[]) {
  // Check for the correct number of arguments
  if (argc != 2) {
    printf("Usage: %s <host>\n", argv[0]);
    return 1;
  }

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Set up the server address
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  server.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the FTP command
  char buffer[1024];
  sprintf(buffer, "USER anonymous\n");
  if (send(sock, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the response
  if (recv(sock, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", buffer);

  // Close the socket
  close(sock);
  return 0;
}