//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap/pcap.h>

#define MAX_PACKET_SIZE 65535
#define MAX_SIGNATURE_SIZE 256
#define MAX_SIGNATURES 100

struct signature {
    char *pattern;
    int pattern_size;
    char *description;
    int description_size;
};

struct signature signatures[MAX_SIGNATURES];
int num_signatures = 0;

int load_signatures(char *filename) {
    FILE *fp;
    char line[1024];
    char *signature, *description;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        signature = strtok(line, ",");
        description = strtok(NULL, "\n");

        if (signature == NULL || description == NULL) {
            fprintf(stderr, "Invalid signature format: %s\n", line);
            continue;
        }

        signatures[num_signatures].pattern = strdup(signature);
        signatures[num_signatures].pattern_size = strlen(signature);
        signatures[num_signatures].description = strdup(description);
        signatures[num_signatures].description_size = strlen(description);

        num_signatures++;
    }

    fclose(fp);

    return 0;
}

int main(int argc, char *argv[]) {
    char *interface;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct pcap_pkthdr *header;
    const u_char *data;
    int i, j;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    interface = argv[1];

    if (load_signatures("signatures.txt") < 0) {
        fprintf(stderr, "Error loading signatures\n");
        return 1;
    }

    handle = pcap_open_live(interface, MAX_PACKET_SIZE, 0, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live: %s\n", errbuf);
        return 1;
    }

    while (1) {
        int res;

        res = pcap_next_ex(handle, &header, &data);
        if (res == 0) {
            continue;
        } else if (res == -1) {
            fprintf(stderr, "pcap_next_ex: %s\n", pcap_geterr(handle));
            break;
        }

        for (i = 0; i < num_signatures; i++) {
            for (j = 0; j < header->caplen - signatures[i].pattern_size; j++) {
                if (memcmp(data + j, signatures[i].pattern, signatures[i].pattern_size) == 0) {
                    printf("Packet matched signature: %s\n", signatures[i].description);
                }
            }
        }
    }

    pcap_close(handle);

    return 0;
}