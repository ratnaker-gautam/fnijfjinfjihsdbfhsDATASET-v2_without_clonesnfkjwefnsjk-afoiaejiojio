//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#define SNAP_LEN 1518   // Packet snap length (max bytes per packet)
#define TIMEOUT 1000    // Timeout for packet capturing in milliseconds

static volatile int keepCapturing = 1; // Flag to keep capturing packets

void handle_signal(int signal) {
    if (signal == SIGINT) {
        keepCapturing = 0; // Stop the capturing process
    }
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    FILE *output = (FILE *)args;
    fprintf(output, "Packet length: %d bytes\n", header->len);
    fprintf(output, "Timestamp: %ld.%ld\n", header->ts.tv_sec, header->ts.tv_usec);
    fprintf(output, "====================================\n");
    fflush(output); // Ensure that data is written to the file immediately
}

void *capture_packets(void *arg) {
    char *dev = (char *)arg;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    
    // Open the device for packet capturing
    handle = pcap_open_live(dev, SNAP_LEN, 1, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return NULL;
    }

    // Open output file for logging captured packets
    FILE *output = fopen("captured_packets.log", "w");
    if (output == NULL) {
        fprintf(stderr, "Could not open output file for logging.\n");
        pcap_close(handle);
        return NULL;
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, (u_char *)output);

    // Clean up
    fclose(output);
    pcap_close(handle);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    signal(SIGINT, handle_signal); // Setup signal handler for clean exit

    pthread_t capture_thread;
    // Start packet capturing in a separate thread
    if (pthread_create(&capture_thread, NULL, capture_packets, argv[1]) != 0) {
        fprintf(stderr, "Error creating packet capture thread\n");
        return EXIT_FAILURE;
    }

    // Main loop to keep the program running until interrupted
    while (keepCapturing) {
        sleep(1); // Wait for 1 second
    }

    // Join the thread before exiting
    pthread_join(capture_thread, NULL);
    
    printf("Packet capturing stopped.\n");
    return EXIT_SUCCESS;
}