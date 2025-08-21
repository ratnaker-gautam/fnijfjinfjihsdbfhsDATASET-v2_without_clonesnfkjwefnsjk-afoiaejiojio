//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
  // Get ready to rock and roll!
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];

  // Fire up the firewall!
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed!");
    exit(1);
  }

  // Set up the firewall's address
  memset((char *)&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  portno = 5000;
  serv_addr.sin_port = htons(portno);

  // Bind the firewall to the address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Binding failed!");
    exit(1);
  }

  // Let's listen for incoming connections
  listen(sockfd, 5);

  // Accept incoming connections and filter out the bad guys!
  clilen = sizeof(cli_addr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Accept failed!");
      exit(1);
    }

    // Read the incoming data
    memset(buffer, 0, 256);
    int n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("Reading failed!");
      exit(1);
    }

    // Check if the data is from a known good source
    if (strcmp(buffer, "Knock knock") == 0) {
      // They're a friend! Let them in!
      write(newsockfd, "Who's there?", strlen("Who's there?"));
    } else {
      // They're a stranger! Block them!
      write(newsockfd, "Go away!", strlen("Go away!"));
    }

    // Close the connection
    close(newsockfd);
  }

  // Shut down the firewall
  close(sockfd);

  return 0;
}