//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 65536

static volatile int keep_running = 1;

void handle_sigint(int sig) {
    keep_running = 0;
}

typedef struct {
    char *interface;
    int thread_id;
} capture_arg_t;

void *capture_packets(void *args) {
    capture_arg_t *capture_args = (capture_arg_t *) args;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct pcap_pkthdr header;
    const u_char *packet;

    handle = pcap_open_live(capture_args->interface, BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Thread %d: Unable to open interface %s: %s\n", capture_args->thread_id, capture_args->interface, errbuf);
        pthread_exit(NULL);
    }

    printf("Thread %d: Capturing packets on %s...\n", capture_args->thread_id, capture_args->interface);
    
    while (keep_running) {
        packet = pcap_next(handle, &header);
        if (packet) {
            printf("Thread %d: Captured a packet of length %d\n", capture_args->thread_id, header.len);
        }
    }

    pcap_close(handle);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface1> <interface2> ... <interfaceN>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    signal(SIGINT, handle_sigint);
    pthread_t threads[MAX_THREADS];
    capture_arg_t capture_args[MAX_THREADS];

    int num_interfaces = argc - 1 < MAX_THREADS ? argc - 1 : MAX_THREADS;

    for (int i = 0; i < num_interfaces; i++) {
        capture_args[i].interface = argv[i + 1];
        capture_args[i].thread_id = i;
        int result = pthread_create(&threads[i], NULL, capture_packets, &capture_args[i]);
        if (result) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, result);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < num_interfaces; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Packet capture stopped. Exiting...\n");
    return 0;
}