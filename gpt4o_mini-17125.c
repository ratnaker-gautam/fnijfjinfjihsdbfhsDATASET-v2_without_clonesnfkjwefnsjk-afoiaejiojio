//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 100
#define START_PORT 1
#define END_PORT 65535
#define IP_SIZE 16

char *ip_address;
int port_count = 0;

void *scan_port(void *arg) {
    int port = *(int*)arg;
    struct sockaddr_in target;
    int sock;
    struct timeval timeout;

    memset(&target, '\0', sizeof(target));
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    inet_pton(AF_INET, ip_address, &target.sin_addr);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "The shadows of the void have taken the socket!\n");
        return NULL;
    }

    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    timeout.tv_sec = 1;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    if (connect(sock, (struct sockaddr*)&target, sizeof(target)) == 0) {
        printf("The portal to %d is open like a dreamscape.\n", port);
        port_count++;
    } else {
        printf("The door to %d is closed, shrouded in mystery.\n", port);
    }
    close(sock);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Ah, but you must provide an IP address shivering in the twilight!\n");
        return 1;
    }

    ip_address = argv[1];
    pthread_t threads[MAX_THREADS];
    int ports[MAX_THREADS];

    printf("As the clock strikes, we prepare to journey through the realms of %s...\n", ip_address);

    for (int i = START_PORT; i <= END_PORT; i++) {
        ports[i % MAX_THREADS] = i;

        if (pthread_create(&threads[i % MAX_THREADS], NULL, scan_port, (void*)&ports[i % MAX_THREADS]) != 0) {
            fprintf(stderr, "The threads weave themselves poorly...\n");
            return 1;
        }

        if (i % MAX_THREADS == MAX_THREADS - 1) {
            for (int j = 0; j < MAX_THREADS; j++) {
                pthread_join(threads[j], NULL);
            }
        }
    }
    
    // Join remaining threads
    for (int j = 0; j < END_PORT % MAX_THREADS; j++) {
        pthread_join(threads[j], NULL);
    }

    printf("The expedition through the ether is complete. We found %d open portals!\n", port_count);
    return 0;
}