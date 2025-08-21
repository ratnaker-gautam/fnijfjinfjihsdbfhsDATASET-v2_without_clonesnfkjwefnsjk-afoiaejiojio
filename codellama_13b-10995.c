//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: single-threaded
/*
 * Network Ping Test
 *
 * This program sends a ping request to a specified IP address and prints
 * the response time in milliseconds.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define IP_ADDR "8.8.8.8"
#define PING_TIMEOUT 1000

int main(int argc, char *argv[]) {
  int sock;
  char buffer[BUFFER_SIZE];
  struct sockaddr_in server;
  struct timeval tv;
  int res;

  /* Create a socket for the ping request */
  sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  /* Set the IP address and port of the server */
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr(IP_ADDR);
  server.sin_port = htons(0);

  /* Set the timeout for the ping request */
  tv.tv_sec = PING_TIMEOUT / 1000;
  tv.tv_usec = (PING_TIMEOUT % 1000) * 1000;
  if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
    perror("setsockopt");
    return 1;
  }

  /* Send the ping request to the server */
  if (sendto(sock, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("sendto");
    return 1;
  }

  /* Receive the response from the server */
  res = recv(sock, buffer, BUFFER_SIZE, 0);
  if (res < 0) {
    perror("recv");
    return 1;
  }

  /* Print the response time in milliseconds */
  printf("Response time: %d milliseconds\n", (int)tv.tv_sec * 1000 + (int)tv.tv_usec / 1000);

  /* Close the socket */
  close(sock);

  return 0;
}