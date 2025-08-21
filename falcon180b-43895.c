//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024
#define TIME_OUT 5

int main() {
  int sockfd, n;
  struct sockaddr_in server_addr;
  char send_buffer[BUFFER_SIZE];
  char recv_buffer[BUFFER_SIZE];
  time_t start_time, end_time;
  double elapsed_time;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    printf("Error creating socket\n");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    printf("Error connecting to server\n");
    exit(1);
  }

  start_time = time(NULL);
  send(sockfd, "GET /speedtest.txt HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n", strlen("GET /speedtest.txt HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n"), 0);

  while ((n = read(sockfd, recv_buffer, BUFFER_SIZE)) > 0) {
    recv_buffer[n] = '\0';
    printf("%s", recv_buffer);
  }

  end_time = time(NULL);
  elapsed_time = difftime(end_time, start_time);
  printf("Elapsed time: %f seconds\n", elapsed_time);

  close(sockfd);
  return 0;
}