//MISTRAL-7B DATASET v1.0 Category: Network Packet Monitoring ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define BUF_SIZE 1024

char error[PCAP_ERRBUF_SIZE];
char packet[BUF_SIZE];
struct pcap_pkthdr header;
const u_char filter[] = {"tcp and port 80"};

int main(int argc, char *argv[]) {
    pcap_t *handle;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    handle = pcap_open_live(argv[1], BUF_SIZE, 1, 1000, error);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", error);
        exit(EXIT_FAILURE);
    }

    printf("Capacito mine own quiet heart,\n");
    printf("And lay before me now this packet,\n");
    printf("Which Romeo sent to fair Juliet.\n");

    pcap_compile(handle, filter, 0, 0, NULL);
    pcap_setfilter(handle, filter);

    while (1) {
        int res = pcap_next_ex(handle, &header, packet);
        if (res == 0) continue;

        if (res == -1) {
            fprintf(stderr, "Error: %s\n", error);
            break;
        }

        printf("'Tis new, and with a gentle hand\n");
        printf("He touches this fair form, and hath made\n");
        printf("Complex of my complexion a casket\n");
        printf("O speak again, bright messenger!\n");
        printf("What light through yonder window breaks?\n");
        printf("It is the east, and Juliet is the sun.\n");

        int i;
        for (i = 0; i < header.len; i++)
            printf("%.2X ", packet[i]);
        printf("\n");
    }

    pcap_close(handle);
    return EXIT_SUCCESS;
}