//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define THRESHOLD 5
#define LOG_SIZE 100
#define SPECTRAL_COLOR_LOG "spectral_color_log.txt"

typedef struct {
    char source[50];
    char destination[50];
    int packet_size;
    int timestamp;
} Packet;

typedef struct {
    Packet packets[LOG_SIZE];
    int count;
} PacketLog;

void initialize_packet_log(PacketLog *log) {
    log->count = 0;
}

void dreamify_packet(PacketLog *log, char* source, char* destination, int packet_size) {
    if (log->count < LOG_SIZE) {
        Packet p;
        strcpy(p.source, source);
        strcpy(p.destination, destination);
        p.packet_size = packet_size;
        p.timestamp = (int)time(NULL);
        log->packets[log->count++] = p;
    } else {
        printf("The clouds of data are too dense! Can't store any more packets.\n");
    }
}

void visualize_packets(PacketLog *log) {
    printf("=== Holographic Manifestation of Packet Universe ===\n");
    for (int i = 0; i < log->count; i++) {
        Packet p = log->packets[i];
        printf("Packet %d: [%s] ➔ [%s] | Size: %d B | Time: %d\n",
               i + 1, p.source, p.destination, p.packet_size, p.timestamp);
    }
}

void disrupt_harmony(PacketLog *log) {
    if (log->count > THRESHOLD) {
        printf("⚠️ Warning: Too many packets swirling in the electronic ether! ⚠️\n");
    } else {
        printf("The cosmic balance of packets remains undisturbed.\n");
    }
}

void echo_into_the_void(PacketLog *log) {
    FILE *log_file = fopen(SPECTRAL_COLOR_LOG, "a+");
    if (!log_file) {
        printf("The black hole of file I/O swallowed our path to the spectral log.\n");
        return;
    }

    for (int i = 0; i < log->count; i++) {
        Packet p = log->packets[i];
        fprintf(log_file, "Packet [%d]: [%s] ➔ [%s] | Size: %d B | Time: %d\n",
                i + 1, p.source, p.destination, p.packet_size, p.timestamp);
    }
    fclose(log_file);
    printf("Echoed packet whispers into the spectral log of existence.\n");
}

int main() {
    srand(time(NULL));
    PacketLog myLog;
    initialize_packet_log(&myLog);

    for (int i = 0; i < 10; i++) {
        char source[50];
        char destination[50];
        snprintf(source, sizeof(source), "source%d", rand() % 100);
        snprintf(destination, sizeof(destination), "destination%d", rand() % 100);
        int packet_size = (rand() % 1500) + 1;  // packets size between 1 and 1500

        dreamify_packet(&myLog, source, destination, packet_size);
        sleep(1); // simulate time delay
    }

    visualize_packets(&myLog);
    disrupt_harmony(&myLog);
    echo_into_the_void(&myLog);

    return 0;
}