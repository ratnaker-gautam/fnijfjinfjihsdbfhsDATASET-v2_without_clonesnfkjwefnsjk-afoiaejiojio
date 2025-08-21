//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <openssl/md5.h>

#define PORT 5678
#define BUFSIZE 1024

static pthread_mutex_t lock;
static int shutdown_flag;

static void *handle_client(void *arg) {
    int sockfd = (int) arg;
    char buf[BUFSIZE];
    int n;

    while (!shutdown_flag) {
        n = read(sockfd, buf, BUFSIZE);
        if (n < 0) {
            perror("read");
            break;
        } else if (n == 0) {
            printf("client disconnected\n");
            break;
        }

        pthread_mutex_lock(&lock);
        MD5_CTX ctx;
        MD5_Init(&ctx);
        MD5_Update(&ctx, buf, n);
        unsigned char digest[MD5_DIGEST_LENGTH];
        MD5_Final(digest, &ctx);
        pthread_mutex_unlock(&lock);

        char hexdigest[MD5_DIGEST_LENGTH * 2 + 1];
        for (int i = 0; i < MD5_DIGEST_LENGTH; i++) {
            sprintf(hexdigest + i * 2, "%02x", digest[i]);
        }

        n = write(sockfd, hexdigest, strlen(hexdigest));
        if (n < 0) {
            perror("write");
            break;
        }
    }

    close(sockfd);
    return NULL;
}

int main() {
    int sockfd, newsockfd;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return 1;
    }

    listen(sockfd, 5);

    pthread_mutex_init(&lock, NULL);

    while (!shutdown_flag) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, (void *) newsockfd) != 0) {
            perror("pthread_create");
            break;
        }
    }

    pthread_mutex_destroy(&lock);

    close(sockfd);

    return 0;
}