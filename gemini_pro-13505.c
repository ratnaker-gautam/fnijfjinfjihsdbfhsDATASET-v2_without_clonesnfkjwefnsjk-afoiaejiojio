//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
  // Let us open the gates of our fortress to receive messages
  int listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("Could not open the fortress gates");
    return EXIT_FAILURE;
  }

  // Declare the address of our fortress where messages will be received
  struct sockaddr_in serverAddr;
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_addr.s_addr = INADDR_ANY;
  serverAddr.sin_port = htons(1234);

  // Bind our fortress to the specified address
  if (bind(listenfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
    perror("Could not bind the fortress to the address");
    return EXIT_FAILURE;
  }

  // Prepare our fortress to receive messages
  if (listen(listenfd, 10) < 0) {
    perror("Could not prepare the fortress to receive messages");
    return EXIT_FAILURE;
  }

  while (1) {
    // A herald has arrived at our gates, bearing a message
    int connfd = accept(listenfd, (struct sockaddr *)NULL, NULL);
    if (connfd < 0) {
      perror("Could not receive the message from the herald");
      continue;
    }

    // Let us hear the herald's message
    char buffer[1024];
    int n = read(connfd, buffer, sizeof(buffer));
    if (n < 0) {
      perror("Could not read the herald's message");
      close(connfd);
      continue;
    }

    // The herald has spoken his message, let us respond
    char response[] = "Thy message has been received, good herald";
    write(connfd, response, sizeof(response));

    // Close the gates after responding to the herald
    close(connfd);
  }

  // Our fortress has served its purpose, let us close it down
  close(listenfd);
  return EXIT_SUCCESS;
}