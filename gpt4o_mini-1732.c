//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define MAX_HOSTS 10
#define BUFFER_SIZE 1024
#define PING_COUNT 5

typedef struct {
    char host[BUFFER_SIZE];
    int response_time;
} HostInfo;

HostInfo host_infos[MAX_HOSTS];
int host_count = 0;

void* ping_host(void* arg) {
    HostInfo* host_info = (HostInfo*)arg;
    struct sockaddr_in addr;
    int sock;
    struct timespec start, end;
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "ping -c 1 %s", host_info->host);
    
    for (int i = 0; i < PING_COUNT; i++) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        sock = system(command); // Execute the ping command

        clock_gettime(CLOCK_MONOTONIC, &end);
        
        if (sock == 0) { // Success
            long seconds = end.tv_sec - start.tv_sec;
            long nanoseconds = end.tv_nsec - start.tv_nsec;
            long total_time = seconds * 1000 + nanoseconds / 1000000; // Total time in ms
            host_info->response_time = total_time;
        
            printf("Ping to %s succeeded with response time: %d ms\n", host_info->host, host_info->response_time);
        } else {
            printf("Ping to %s failed\n", host_info->host);
        }
        sleep(1); // Sleep 1 second between pings
    }
    
    return NULL;
}

void read_hosts(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open hosts file");
        exit(EXIT_FAILURE);
    }

    while (fgets(host_infos[host_count].host, sizeof(host_infos[host_count].host), file) != NULL) {
        host_infos[host_count].host[strcspn(host_infos[host_count].host, "\n")] = 0; // Remove newline
        host_count++;
        if (host_count >= MAX_HOSTS) break;
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hosts_file>\n", argv[0]);
        return 1;
    }

    read_hosts(argv[1]);
    
    pthread_t threads[MAX_HOSTS];
    
    for (int i = 0; i < host_count; i++) {
        pthread_create(&threads[i], NULL, ping_host, (void*)&host_infos[i]);
    }

    for (int i = 0; i < host_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Ping monitoring complete for %d hosts.\n", host_count);
    
    return 0;
}