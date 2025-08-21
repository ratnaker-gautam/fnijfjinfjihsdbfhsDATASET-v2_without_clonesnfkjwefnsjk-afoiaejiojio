//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock; // socket
  int val; // value to send
  struct sockaddr_in server; // server address
  struct sockaddr_in client; // client address
  socklen_t client_len = sizeof(client); // size of client address
  char buffer[256]; // buffer for data

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // set address of server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1"); // use local host
  server.sin_port = htons(PORT);

  // connect to server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connection failed");
    exit(1);
  }

  // send value to server
  val = 42; // choose any value you like
  send(sock, &val, sizeof(val), 0);

  // receive value from server
  recv(sock, buffer, 256, 0);
  val = ntohl(*(int *)buffer); // convert received value to host byte order

  // print received value
  printf("Received value: %d\n", val);

  // close socket
  close(sock);

  return 0;
}