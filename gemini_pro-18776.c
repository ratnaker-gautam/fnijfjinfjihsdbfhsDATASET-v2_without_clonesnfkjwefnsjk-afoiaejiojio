//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: retro
/*
 *                  ___
 *     .-,            (_'`)
 *    /   \            /   \
 *   /     \        .-'     \
 *  /       \      /       \
 * /         \    /         \
* /    _.-.-.\__/         /|
*|    (  \   \.-<         / |
*|\    \_/   \       .-'  / /
/\ \   \_   \    .-'    .' /
\ \\   \-\   \  /    .-'. /
 \ \   \  \   \/ .'    .' /
  \ \   \  \   /   .--'  /
   \ \   \  \ /   /      /
    \ \   \  \  /      /
     \ \   \  \/      /
      \ \   \____.-'/
       \ \   \_______/
        \ \   \.-.___.'
         \ \   \_/_/_/
          \ \   \  ;   ;
           \ \   \_/_/_/_
            \ \   \  ;   ;
             \ \   \  \  |
              \ \    \ \ |
               \ \   \ \ |
                \ \   \ \ |
                 \ \   \ \ /
                  \ \   \  /
                   \ \    \_/
                    \ \  \   \
                     \ \  \___L
                      \ \  \__ \
                       \ \__\  \ \
                        \___\  \ \
                           \ \__\ \
                            \___\ \
                               \___\
                                  `
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21
#define HOSTNAME "ftp.example.com"

int main() {
  // Connect to the FTP server
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr(HOSTNAME);
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send the USER command
  char buf[1024];
  sprintf(buf, "USER anonymous\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s", buf);

  // Send the PASS command
  sprintf(buf, "PASS anonymous@example.com\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s", buf);

  // Send the LIST command
  sprintf(buf, "LIST\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s", buf);

  // Close the connection
  close(sockfd);

  return 0;
}