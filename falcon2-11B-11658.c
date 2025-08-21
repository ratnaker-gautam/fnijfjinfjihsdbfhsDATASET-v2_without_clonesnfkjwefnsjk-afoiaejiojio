//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFSIZE 1024

int main()
{
   int sockfd;
   struct sockaddr_in serv_addr;
   char buffer[BUFSIZE];
   
   // create a socket file descriptor
   if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
   {
      perror("Error creating socket");
      exit(EXIT_FAILURE);
   }

   // define the structure of the server address
   serv_addr.sin_family = AF_INET;
   serv_addr.sin_port = htons(8080);
   serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

   // connect to the server
   if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
   {
      perror("Error connecting");
      exit(EXIT_FAILURE);
   }

   while (1)
   {
      int n = recv(sockfd, buffer, BUFSIZE, 0);
      if (n < 0)
      {
         perror("Error reading from socket");
         exit(EXIT_FAILURE);
      }
      else
      {
         printf("%s\n", buffer);
      }
   }

   close(sockfd);
   return 0;
}