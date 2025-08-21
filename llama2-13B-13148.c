//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
  int sock, port;
  struct sockaddr_in server_addr;
  char recv_buf[1024];
  char send_buf[1024];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("smtp.gmail.com");
  port = htons(PORT);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // Send greeting message
  send_buf[0] = 'G';
  send_buf[1] = 'R';
  send_buf[2] = 'M';
  send_buf[3] = 'T';
  send_buf[4] = 'E';
  send_buf[5] = 'C';
  send_buf[6] = 'T';
  send_buf[7] = 'O';
  send_buf[8] = 'M';
  send_buf[9] = 'E';
  send(sock, send_buf, 10, 0);

  // Receive response message
  recv_buf[0] = '\0';
  recv(sock, recv_buf, 1024, 0);

  // Print the response message
  printf("Received message: %s\n", recv_buf);

  // Close the socket
  close(sock);

  return 0;
}