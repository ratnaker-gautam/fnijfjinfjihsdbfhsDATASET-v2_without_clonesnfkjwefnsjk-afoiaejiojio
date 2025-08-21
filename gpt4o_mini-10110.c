//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <pthread.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

// Global variables
volatile int running = 1;
pcap_t *handle;

// Function to handle captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet with length: %d\n", header->len);
    // Here we can process the packet further if needed
}

// Thread function to monitor packets
void *monitor_packets(void *arg) {
    while (running) {
        // Capture packets
        pcap_loop(handle, 10, packet_handler, NULL);
        usleep(100000); // Sleep to prevent busy-waiting
    }
    return NULL;
}

// Signal handler to stop the program gracefully
void signal_handler(int signo) {
    running = 0;
}

int main(int argc, char *argv[]) {
    char *dev; // Device to monitor
    char errbuf[PCAP_ERRBUF_SIZE];

    // Register SIGINT handler to allow graceful exit
    signal(SIGINT, signal_handler);

    // Find a suitable network device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find device: %s\n", errbuf);
        return 1;
    }
    printf("Using device: %s\n", dev);

    // Open the device for packet capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Create a thread for monitoring packets
    pthread_t monitor_thread;
    if (pthread_create(&monitor_thread, NULL, monitor_packets, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        pcap_close(handle);
        return 3;
    }

    // Wait for the thread to finish
    pthread_join(monitor_thread, NULL);

    // Cleanup
    printf("Exiting packet monitoring...\n");
    pcap_close(handle);
    return 0;
}