//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <netdb.h>
#include <pthread.h>

#define MAX 10
#define PORT "1234"
#define SERVER "localhost"
#define INTERVAL 1000

struct hostent *server;
int sock;

void *thread(void *arg) {
    int i;
    for(i=0; i<MAX; i++) {
        send(sock, &i, sizeof(int), 0);
        sleep(INTERVAL);
    }
    close(sock);
    pthread_exit(0);
}

int main() {
    int i, ret, sd;
    pthread_t thread_id[MAX];

    for(i=0; i<MAX; i++) {
        ret = pthread_create(&thread_id[i], NULL, thread, (void *)i);
        if(ret) {
            printf("pthread_create() failed\n");
            exit(1);
        }
    }

    for(i=0; i<MAX; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}