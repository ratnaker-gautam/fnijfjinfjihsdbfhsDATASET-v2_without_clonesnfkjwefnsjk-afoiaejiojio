//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PKT_SIZE 65536
#define MAX_NUM_THREADS 10

pcap_t *pcap_handle;
char *dev = NULL;
char errbuf[PCAP_ERRBUF_SIZE];

pthread_t threads[MAX_NUM_THREADS];

void *packet_handler(void *arg) {
    pcap_t *pcap_handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_handler handler;

    pcap_handle = (pcap_t *) arg;
    handler = (pcap_handler) pcap_dispatch;

    pcap_loop(pcap_handle, -1, handler, NULL);

    return NULL;
}

int main(int argc, char **argv) {
    int i, opt_index = 0;
    char *filter_exp;
    bpf_u_int32 mask;
    bpf_u_int32 net;
    struct bpf_program fp;
    int ret = 0;
    int num_threads = 1;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <device> [<filter_expression>]\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    // Open device for capturing
    if ((pcap_handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf)) == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Set filter expression
    if (argc > 2) {
        filter_exp = argv[2];
        if (pcap_compile(pcap_handle, &fp, filter_exp, 1, mask)!= 0) {
            fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(pcap_handle));
            exit(1);
        }
        if (pcap_setfilter(pcap_handle, &fp)!= 0) {
            fprintf(stderr, "Error setting filter expression: %s\n", pcap_geterr(pcap_handle));
            exit(1);
        }
    }

    // Start capturing
    if (pcap_activate(pcap_handle)!= 0) {
        fprintf(stderr, "Error activating device: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    // Spawn threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, packet_handler, pcap_handle);
    }

    // Wait for threads to finish
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close device
    pcap_close(pcap_handle);

    return 0;
}