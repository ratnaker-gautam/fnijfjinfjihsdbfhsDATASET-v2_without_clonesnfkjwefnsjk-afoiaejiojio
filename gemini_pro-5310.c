//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024
#define TIMEOUT  10

void die(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd, n, bytes_total;
    struct sockaddr_in servaddr;
    char buf[BUFSIZE];
    struct timeval start, end;
    double elapsed;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        die("socket");
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(32123);
    if (inet_aton(argv[1], &servaddr.sin_addr) == 0) {
        fprintf(stderr, "inet_aton: %s", argv[1]);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        die("connect");
    }

    printf("Connected to server at %s\n", argv[1]);

    gettimeofday(&start, NULL);

    for (n = 0; n < BUFSIZE; n++) {
        buf[n] = '0' + n % 10;
    }

    bytes_total = 0;
    while (bytes_total < 1000000) {
        if ((n = send(sockfd, buf, BUFSIZE, 0)) < 0) {
            die("send");
        }
        bytes_total += n;
        printf("Sent %d bytes, total %d bytes\n", n, bytes_total);
    }

    gettimeofday(&end, NULL);

    elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;

    printf("Elapsed time: %f seconds\n", elapsed);

    printf("Speed: %f Mbps\n", (bytes_total / 1000000.0) / elapsed);

    close(sockfd);

    return 0;
}