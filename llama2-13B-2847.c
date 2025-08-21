//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define HOST_RANGE 10  // range of hosts to scan

int main() {
  // initialize scan variables
  int sock = 0;
  struct sockaddr_in server_addr;
  struct hostent *server_host;
  char buffer[1024];

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set address and port for scan
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(1234); // random port
  server_addr.sin_addr.s_addr = INADDR_ANY; // any host

  // start scanning
  for (int i = 0; i < HOST_RANGE; i++) {
    for (int j = 0; j < PORT_RANGE; j++) {
      // construct socket address
      server_addr.sin_port = htons(j + 1);
      server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // loopback

      // connect to server
      if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        continue;
      }

      // send hello message
      send(sock, "Hello, my dear server!", 13, 0);

      // receive response
      recv(sock, buffer, 1024, 0);

      // print response
      printf("Received message from %s:%d: %s\n",
             inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port), buffer);

      // close connection
      close(sock);
    }
  }

  // close socket
  close(sock);

  return 0;
}