//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  // Server IP address and port
  char *server_ip = "127.0.0.1";
  int server_port = 5432;

  // Create a TCP socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0)
  {
    perror("socket");
    return -1;
  }

  // Set the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(server_ip);
  server_addr.sin_port = htons(server_port);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
  {
    perror("connect");
    return -1;
  }

  // Send data to the server
  char *data = "Hello, world!";
  int data_len = strlen(data);
  if (send(sock, data, data_len, 0) < 0)
  {
    perror("send");
    return -1;
  }

  // Receive data from the server
  char buffer[1024];
  int buffer_len = 1024;
  if (recv(sock, buffer, buffer_len, 0) < 0)
  {
    perror("recv");
    return -1;
  }

  // Print the received data
  printf("%s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}