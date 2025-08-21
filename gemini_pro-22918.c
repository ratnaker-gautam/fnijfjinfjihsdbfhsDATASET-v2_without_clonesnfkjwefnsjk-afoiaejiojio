//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>

#define PORT 8080
#define BUF_SIZE 1024

struct timeval t0, t1;

int main() {
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }
    
    gettimeofday(&t0, NULL);

    char buf[BUF_SIZE];
    int n;

    while (1) {
        bzero(buf, BUF_SIZE);
        n = read(sockfd, buf, BUF_SIZE);
        if (n == 0) {
            break;
        }
        
        gettimeofday(&t1, NULL);
        double elapsed = (t1.tv_sec - t0.tv_sec) * 1000.0 + (t1.tv_usec - t0.tv_usec) / 1000.0;
        printf("Received %d bytes in %f ms\n", n, elapsed);
        t0 = t1;
        
        write(sockfd, buf, n);
    }

    close(sockfd);

    return 0;
}