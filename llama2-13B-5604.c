//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 /* range of ports to scan */
#define IP_ADDRESS "192.168.1.100" /* target IP address */

int main() {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[1024];

  /* create a socket */
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  /* set address and port of target server */
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

  /* set up the socket to listen for incoming connections */
  listen(sock, 5);

  printf("Listening for incoming connections...\n");

  while (1) {
    /* accept an incoming connection */
    sock = accept(sock, (struct sockaddr *)NULL, NULL);

    printf("Connection accepted from IP address %s, port %d\n",
           inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    /* read data from the client */
    read(sock, buffer, 1024);

    /* check if the client is a port scanner */
    if (strstr(buffer, "PORT") != NULL) {
      port = atoi(strtok(buffer, " "));

      if (port >= PORT_RANGE) {
        printf("Client is a port scanner, port %d is open\n", port);
      } else {
        printf("Client is a port scanner, but port %d is closed\n", port);
      }
    }

    /* send a response back to the client */
    char *response = "This is a scientific port scanner, my dear client!";
    send(sock, response, strlen(response), 0);

    /* close the connection */
    close(sock);
  }

  return 0;
}