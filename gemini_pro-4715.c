//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  // What? You want to reach out to a website? I'm shocked!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("Oops, something went wrong! Can't create a socket!");
    return -1;
  }

  // Where are you going? Let me check my map...
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(80); // Default HTTP port
  if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
    printf("Hmm, that address doesn't look right!");
    return -1;
  }

  // Knock, knock! Is anyone home?
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("Oh no! We couldn't reach the website!");
    return -1;
  }

  // Let's say hello!
  char *request = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) < 0) {
    printf("Oops, our message didn't go through!");
    return -1;
  }

  // What's the response? I'm all ears...
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    printf("Hmm, no response from the website!");
    return -1;
  }

  // Time to show off what we got!
  printf("Wow, here's what the website said:\n");
  printf("%s", buffer);

  // All done! Time to clean up our mess...
  close(sockfd);
  return 0;
}