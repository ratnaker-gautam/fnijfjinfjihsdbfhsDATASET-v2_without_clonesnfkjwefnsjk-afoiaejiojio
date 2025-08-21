//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX 100
#define PORT "80"
#define THREADS 10

int count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *scan(void *arg) {
    char ip[16];
    int i, j, k;

    for(i=1; i<256; i++) {
        for(j=1; j<256; j++) {
            for(k=1; k<256; k++) {
                sprintf(ip, "%d.%d.%d.%d", i, j, k, 1);
                if(inet_aton(ip, &(struct in_addr){0})!= 0) {
                    pthread_mutex_lock(&mutex);
                    if(count < MAX) {
                        printf("%s\n", ip);
                        count++;
                    }
                    pthread_mutex_unlock(&mutex);
                }
            }
        }
    }

    return NULL;
}

int main() {
    int i, sd, ret;
    struct ifreq ifr;
    char mac[18];

    for(i=0; i<THREADS; i++) {
        pthread_t thread_id;
        ret = pthread_create(&thread_id, NULL, scan, NULL);
        if(ret!= 0) {
            printf("Error creating thread\n");
            exit(1);
        }
    }

    while(1) {
        sleep(1);
    }

    return 0;
}