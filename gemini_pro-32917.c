//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <pthread.h>

#define MAX_PACKETS 10000

typedef struct {
    char *interface;
    pcap_t *handle;
    pthread_t thread;
} scanner_t;

int packet_handler(u_char *args, const struct pcap_pkthdr *header,
                   const u_char *packet)
{
    scanner_t *scanner = (scanner_t *)args;

    printf("Received packet on %s\n", scanner->interface);
    printf("Packet length: %d\n", header->len);
    printf("Packet data: %s\n", packet);

    return 0;
}

void *scanner_thread(void *args)
{
    scanner_t *scanner = (scanner_t *)args;

    while (1) {
        pcap_dispatch(scanner->handle, MAX_PACKETS, packet_handler, (u_char *)scanner);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    char *interface;
    scanner_t scanner;

    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    interface = argv[1];

    scanner.interface = interface;
    scanner.handle = pcap_open_live(interface, BUFSIZ, 1, 1000, NULL);
    if (scanner.handle == NULL) {
        printf("Error opening interface %s\n", interface);
        return EXIT_FAILURE;
    }

    if (pthread_create(&scanner.thread, NULL, scanner_thread, &scanner) != 0) {
        printf("Error creating thread\n");
        return EXIT_FAILURE;
    }

    pthread_join(scanner.thread, NULL);
    pcap_close(scanner.handle);

    return EXIT_SUCCESS;
}