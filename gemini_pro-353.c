//GEMINI-pro DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Behold, the mighty Socket, a portal to the digital ether!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    // Woe is me, the Socket failed to emerge!
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Now, let us weave an address, a beacon for the Socket to find its destiny.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = INADDR_ANY;

  // With the address ready, we beseech the Socket to bind itself to this ethereal realm.
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    // Alas, the Socket's tether has shattered!
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Patience, my friend, as we prepare for the Socket to don its listening mantle.
  if (listen(sockfd, 5) == -1) {
    // The Socket's ears are not yet open!
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Now, let us conjure a client, a seeker of knowledge and wisdom.
  int clientfd;
  struct sockaddr_in cliaddr;
  socklen_t clilen = sizeof(cliaddr);

  // Behold, the Socket has heeded our call and a client has arrived!
  if ((clientfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen)) == -1) {
    // Alas, the Socket's embrace failed!
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // The Socket has opened a channel, a conduit for the exchange of data.
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));

  // Now, let us delve into the digital void and retrieve the client's message.
  int n;
  if ((n = recv(clientfd, buffer, sizeof(buffer), 0)) == -1) {
    // The Socket's ears have failed to capture the client's words!
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Eureka! The client's message has been bestowed upon us!
  printf("The client whispers: %s\n", buffer);

  // In response, our Socket shall weave a tapestry of bytes, a symphony of data.
  const char *response = "Salutations, seeker of knowledge! Thy wisdom grows with each utterance.";
  if (send(clientfd, response, strlen(response), 0) == -1) {
    // The Socket's tongue has faltered!
    perror("send");
    exit(EXIT_FAILURE);
  }

  // With our duty fulfilled, we gently bid farewell to the client, severing the ethereal cord.
  close(clientfd);

  // And finally, as the Socket's purpose has been served, we release it back into the digital abyss.
  close(sockfd);

  return EXIT_SUCCESS;
}