//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pcap.h>

// Function prototypes
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_stats();

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];
int count = 0;
int threshold = 10;
time_t start_time, end_time;

// Callback function for processing packets
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    count++;

    // Check for intrusion
    if (count > threshold) {
        printf("Intrusion detected!\n");
        end_time = time(NULL);
        print_stats();
        exit(1);
    }
}

// Function to print statistics
void print_stats() {
    double duration = difftime(end_time, start_time);
    printf("Total packets captured: %d\n", count);
    printf("Duration of capture: %.2f seconds\n", duration);
    printf("Average packets per second: %.2f\n", count / duration);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    handle = pcap_open_live(argv[1], BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        exit(1);
    }

    start_time = time(NULL);
    pcap_loop(handle, -1, process_packet, NULL);

    pcap_close(handle);
    return 0;
}