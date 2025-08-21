//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void port_scanner(int sockfd) {
  struct sockaddr_in server_addr;
  socklen_t server_len = sizeof(server_addr);
  char *host_name = "google.com"; // replace with your desired hostname
  int i, port;

  // initialize socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // replace with your desired port number
  inet_pton(AF_INET, host_name, &server_addr.sin_addr);

  // connect to server
  connect(sockfd, (struct sockaddr *)&server_addr, server_len);

  // loop through all available ports
  for (i = 1; i <= PORT_RANGE; i++) {
    port = htons(i);
    send(sockfd, &port, sizeof(port), 0);

    // receive response from server
    recv(sockfd, &port, sizeof(port), 0);

    // check if port is open
    if (port == 0) {
      printf("Port %d is open\n", i);
    } else {
      printf("Port %d is closed\n", i);
    }
  }

  // close socket
  close(sockfd);
}

int main() {
  int sockfd;

  // create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // bind socket to any available address and port
  struct sockaddr_in my_addr;
  my_addr.sin_family = AF_INET;
  my_addr.sin_port = htons(0);
  inet_pton(AF_INET, "0.0.0.0", &my_addr.sin_addr);
  bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr));

  // listen for incoming connections
  listen(sockfd, 5);

  // accept incoming connection
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

  // start port scanning
  port_scanner(sockfd);

  return 0;
}