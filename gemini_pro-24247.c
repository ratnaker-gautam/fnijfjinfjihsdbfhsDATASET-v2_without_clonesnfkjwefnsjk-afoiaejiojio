//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: expert-level
// C Intrusion Detection System (IDS) Example

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap/pcap.h>
#include <regex.h>
#include <time.h>

// Network interface to monitor
#define INTERFACE "eth0"

// Sniffing timeout (in milliseconds)
#define SNIFF_TIMEOUT 1000

// Signatures database file
#define SIGNATURES_FILE "signatures.db"

// Maximum number of signatures to load
#define MAX_SIGNATURES 1000

// Maximum length of a signature
#define MAX_SIGNATURE_LEN 1024

// Signature structure
typedef struct {
    char signature[MAX_SIGNATURE_LEN];
    char description[MAX_SIGNATURE_LEN];
} signature_t;

// Signatures database
signature_t signatures[MAX_SIGNATURES];
int num_signatures = 0;

// Packet capture handle
pcap_t *handle;

// Regular expression for matching signatures
regex_t regex;

// Function to compile a regular expression
int compile_regex(const char *pattern) {
    int status = regcomp(&regex, pattern, REG_EXTENDED | REG_NOSUB);
    if (status != 0) {
        char error_buffer[PCAP_ERRBUF_SIZE];
        regerror(status, &regex, error_buffer, sizeof(error_buffer));
        fprintf(stderr, "Error compiling regular expression: %s\n", error_buffer);
        return -1;
    }
    return 0;
}

// Function to load signatures from a file
int load_signatures(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening signatures file");
        return -1;
    }

    char line[MAX_SIGNATURE_LEN];
    while (fgets(line, MAX_SIGNATURE_LEN, fp) != NULL) {
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }

        char *signature = strtok(line, "\t");
        char *description = strtok(NULL, "\n");

        if (signature != NULL && description != NULL) {
            strcpy(signatures[num_signatures].signature, signature);
            strcpy(signatures[num_signatures].description, description);
            num_signatures++;
        }
    }

    fclose(fp);
    return 0;
}

// Function to handle incoming packets
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    // Extract the payload from the packet
    const u_char *payload = packet + header->caplen;

    // Iterate over all signatures
    for (int i = 0; i < num_signatures; i++) {
        // Compile the signature as a regular expression
        if (compile_regex(signatures[i].signature) == -1) {
            continue;
        }

        // Match the signature against the payload
        if (regexec(&regex, (const char *)payload, 0, NULL, 0) == 0) {
            // Signature matched, log the intrusion
            time_t timestamp = time(NULL);
            struct tm *tm = localtime(&timestamp);
            char timestamp_str[32];
            strftime(timestamp_str, sizeof(timestamp_str), "%c", tm);
            fprintf(stderr, "[%s] Intrusion detected: %s\n", timestamp_str, signatures[i].description);
        }
    }
}

// Main function
int main() {
    // Load signatures from the database
    if (load_signatures(SIGNATURES_FILE) == -1) {
        return EXIT_FAILURE;
    }

    // Open the network interface for sniffing
    handle = pcap_open_live(INTERFACE, 65535, 1, SNIFF_TIMEOUT, NULL);
    if (handle == NULL) {
        perror("Error opening network interface");
        return EXIT_FAILURE;
    }

    // Set the packet handling function
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the network interface
    pcap_close(handle);

    return EXIT_SUCCESS;
}