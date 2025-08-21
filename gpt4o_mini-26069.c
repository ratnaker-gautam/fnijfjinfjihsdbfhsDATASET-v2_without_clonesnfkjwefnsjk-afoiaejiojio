//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: medieval
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Behold! The Enchanted Packet Monitoring Caster

// A noble quest to listen to the whispers of the network
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    time_t now = time(NULL);
    char *time_str = ctime(&now);
    time_str[strlen(time_str) - 1] = '\0'; // Remove newline from the time string

    // A parchment to inscribe the vital knowledge of each packet
    printf("Timestamp: %s\n", time_str);
    printf("Captured Packet Length: %d bytes\n", header->len);
    printf("Payload:\n");

    // Display the wizard's hex and ascii representation of the packet
    for (int i = 0; i < header->len; i++) {
        // Print hex representation
        printf("%02x ", packet[i]);
        // Print ascii representation
        if (i % 16 == 15) {
            printf(" | ");
            for (int j = i - 15; j <= i; j++) {
                printf("%c", (packet[j] >= 32 && packet[j] <= 126) ? packet[j] : '.');
            }
            printf("\n");
        }
    }
    printf("\n");

    // An ancient incantation to gracefully exit upon reaching the packet count
    printf("---------------------------------------------------\n");
}

int main() {
    // The noble steed with which we embark upon our journey: the network interface
    char *dev;     // The name of the interface to capture on
    char error_buffer[PCAP_ERRBUF_SIZE]; // The buffer for error messages

    // Seek ye the list of interfaces available to the brave soul!
    dev = pcap_lookupdev(error_buffer);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a valid device: %s\n", error_buffer);
        return 1;
    }

    // The wise elder pcap handler takes its place in our quest
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, error_buffer);
        return 1;
    }

    // The herald of the multitudes of packets to be captured
    printf("Commencing the capture of packets on the noble %s...\n", dev);

    // The ongoing quest to capture thy packets
    pcap_loop(handle, 10, packet_handler, NULL); // Captures 10 packets

    // A grand farewell to the network interface
    pcap_close(handle);
    printf("The journey has concluded, my brave compatriots!\n");

    return 0;
}