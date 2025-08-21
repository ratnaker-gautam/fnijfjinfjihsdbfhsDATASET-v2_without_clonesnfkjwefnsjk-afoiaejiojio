//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define MAX_PACKETS 100
#define SNAP_LEN 1518 // max bytes to capture per packet

typedef struct {
    pcap_t *handle;
    char *filter_exp;
    struct bpf_program fp; // compiled filter expression
} packet_monitor_t;

void *capture_packets(void *arg) {
    packet_monitor_t *monitor = (packet_monitor_t *)arg;
    struct pcap_pkthdr header;
    const u_char *packet;
    
    while (1) {
        packet = pcap_next(monitor->handle, &header);
        if (packet == NULL) {
            // handle error or timeout
            continue;
        }

        printf("Packet captured: Length: %d\n", header.len);
        // You can add code here to parse packet details.
        
        // Simulating processing time
        struct timespec ts = {0, 50000000}; // 50 ms
        nanosleep(&ts, NULL);
    }
    return NULL;
}

void setup_packet_capture(packet_monitor_t *monitor) {
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Open the live capture interface
    monitor->handle = pcap_open_live("eth0", SNAP_LEN, 1, 1000, errbuf);
    if (monitor->handle == NULL) {
        fprintf(stderr, "Could not open device eth0: %s\n", errbuf);
        exit(EXIT_FAILURE);
    }
    
    // Compile the filter expression
    if (pcap_compile(monitor->handle, &monitor->fp, monitor->filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", monitor->filter_exp, pcap_geterr(monitor->handle));
        exit(EXIT_FAILURE);
    }
    
    // Set the filter
    if (pcap_setfilter(monitor->handle, &monitor->fp) == -1) {
        fprintf(stderr, "Could not set filter %s: %s\n", monitor->filter_exp, pcap_geterr(monitor->handle));
        exit(EXIT_FAILURE);
    }

    printf("Packet capture setup complete, starting capture...\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filter_expression>\n", argv[0]);
        return EXIT_FAILURE;
    }

    packet_monitor_t monitor;
    monitor.filter_exp = argv[1];
    
    setup_packet_capture(&monitor);
    
    pthread_t capture_thread;
    if (pthread_create(&capture_thread, NULL, capture_packets, (void *)&monitor) != 0) {
        fprintf(stderr, "Error creating capture thread\n");
        return EXIT_FAILURE;
    }

    // Main thread could be used for other tasks
    while (1) {
        printf("Main thread running, use Ctrl+C to stop...\n");
        sleep(5);
    }

    // Cleanup (never reached in this example)
    pcap_freecode(&monitor.fp);
    pcap_close(monitor.handle);
    
    return EXIT_SUCCESS;
}