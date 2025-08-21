//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Romeo and Juliet
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <strings.h>

int main(int argc, char *argv[]) {
  // Romeo's fair server
  int listenfd, connfd, port = 8080;
  struct sockaddr_in servaddr;

  // Create the socket, a portal to the data's lair
  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("Socket creation failed, alas!");
    exit(1);
  }

  // Bind the socket to the port, like Juliet's balcony
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(port);
  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("Bind failed, woe is me!");
    exit(1);
  }

  // Listen for connections, like Romeo waiting for Juliet's kiss
  if (listen(listenfd, 10) != 0) {
    perror("Listen failed, patience wears thin!");
    exit(1);
  }

  // Infinite loop, like the love between Romeo and Juliet
  while (1) {
    // Accept connections, like Romeo's first embrace
    connfd = accept(listenfd, (struct sockaddr *)NULL, NULL);
    if (connfd < 0) {
      perror("Accept failed, sorrow fills my heart!");
      exit(1);
    }

    // Send a message, like Romeo's sweet nothings
    char *message = "Verona's love, doth greet thee! <3";
    send(connfd, message, strlen(message), 0);

    // Close the connection, like the parting of lovers
    close(connfd);
  }

  // Close the socket, a final farewell
  close(listenfd);
  return 0;
}