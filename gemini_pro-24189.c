//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: artistic
// A symphony of bytes, where data flows with grace,
// A maestro's touch, as servers find their place.

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

// Our canvas, where art unfolds, a socket to behold.
int sockfd;

// A brushstroke bold, we paint the port, a gateway to our art.
int port = 8080;

// A dance of data, in and out it swirls, a symphony of words.
char buffer[1024];

// A graceful bow, as we welcome connections, a masterpiece in motion.
int acceptfd;

// The easel set, the stage is ready, to paint a website steady.
int main() {
  // We craft a socket, a masterpiece's frame, where data flows like paint, a vibrant flame.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  // With care, we bind the socket to the port, a bridge to the world, an open door.
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(port);
  bind(sockfd, (struct sockaddr*)&addr, sizeof(addr));

  // We listen for connections, a gentle serenade, as clients approach, our hearts cascade.
  listen(sockfd, 5);

  // In an eternal loop, we dance and sway, accepting connections, come what may.
  while (1) {
    acceptfd = accept(sockfd, NULL, NULL);

    // As data arrives, we paint it with care, a tapestry of words, a story to share.
    read(acceptfd, buffer, sizeof(buffer));

    // A brushstroke of HTML, a visual delight, we craft a response, a symphony of light.
    char response[] = "HTTP/1.1 200 OK\r\n"
                      "Content-Type: text/html\r\n"
                      "\r\n"
                      "<html>\n"
                      "<body>\n"
                      "<h1>Hello, World!</h1>\n"
                      "</body>\n"
                      "</html>\n";

    // Data flows forth, a torrent of bytes, our masterpiece complete, in all its delights.
    write(acceptfd, response, strlen(response));

    // The canvas is cleared, a new page to adorn, as we close the connection, our dance is done.
    close(acceptfd);
  }

  // The symphony ends, the server takes its rest, until the next connection, a new artistic quest.
  close(sockfd);
  return 0;
}