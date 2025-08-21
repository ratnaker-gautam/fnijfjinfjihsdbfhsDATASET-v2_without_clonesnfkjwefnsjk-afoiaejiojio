//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFSIZE 1024

int main() {
    int listenfd, connfd, remotefd;
    char buf[BUFFSIZE];
    unsigned int remotelen;
    struct sockaddr_in listenaddr, remoteaddr;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&listenaddr, 0, sizeof(listenaddr));
    listenaddr.sin_family = AF_INET;
    listenaddr.sin_port = htons(8080);
    listenaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listenfd, (struct sockaddr *)&listenaddr, sizeof(listenaddr)) == -1) {
        perror("bind");
        close(listenfd);
        return EXIT_FAILURE;
    }

    if (listen(listenfd, 5) == -1) {
        perror("listen");
        close(listenfd);
        return EXIT_FAILURE;
    }

    while (1) {
        remotelen = sizeof(remoteaddr);
        connfd = accept(listenfd, (struct sockaddr *)&remoteaddr, &remotelen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        int i=0;
        char * host = strstr(buf,"Host: ");
        host+=6;
        char * end = strstr(host,"\r\n");
        char newhost[end-host+1];
        strncpy(newhost,host,end-host);
        printf("Host:  %s\n",newhost);
        while(i<sizeof(newhost)){
          if(newhost[i]==':'){
            newhost[i]='\0';
          }
          i++;
        }
        int remoteport = 80;
        if(i<sizeof(newhost)){
          remoteport = atoi(newhost+i); 
          printf("Port: %d \n",remoteport);
        }
        remotefd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in remoteaddr2;
        memset(&remoteaddr2, 0, sizeof(remoteaddr2));
        remoteaddr2.sin_family = AF_INET;
        remoteaddr2.sin_port = htons(remoteport);
        remoteaddr2.sin_addr.s_addr = inet_addr(newhost);
        if (connect(remotefd, (struct sockaddr *)&remoteaddr2, sizeof(remoteaddr2)) == -1) {
            perror("connect");
            close(connfd);
            continue;
        }

        while (1) {
            int n = read(connfd, buf, BUFFSIZE);
            if (n == 0) {
                break;
            } else if (n == -1) {
                perror("read");
                break;
            }

            if (write(remotefd, buf, n) == -1) {
                perror("write");
                break;
            }
        }

        close(connfd);
        close(remotefd);
    }

    close(listenfd);
    return EXIT_SUCCESS;
}