//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SNAPSHOTS 10

typedef struct {
    size_t size;
    time_t timestamp;
} Snapshot;

static Snapshot snapshots[MAX_SNAPSHOTS];
static size_t snapshot_count = 0;

static void take_snapshot(size_t current_usage) {
    if (snapshot_count >= MAX_SNAPSHOTS) {
        snapshot_count = 0;
    }

    snapshots[snapshot_count].size = current_usage;
    snapshots[snapshot_count].timestamp = time(NULL);

    snapshot_count++;
}

static void print_snapshots() {
    printf("RAM usage snapshots:\n");
    for (int i = 0; i < snapshot_count; i++) {
        time_t seconds = difftime(time(NULL), snapshots[i].timestamp);
        printf("%zu bytes at %s (%ld seconds ago)\n", snapshots[i].size, ctime(&snapshots[i].timestamp), seconds);
    }
}

static size_t get_current_ram_usage() {
    // This function should be replaced with actual code to get the current RAM usage.
    return 42; // For testing purposes only!
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    while (true) {
        size_t current_usage = get_current_ram_usage();
        take_snapshot(current_usage);

        int random_number = rand() % 100;
        if (random_number == 42) {
            printf("Whoa, we're using exactly 42 bytes of RAM! This is a sign!\n");
        } else if (random_number == 69) {
            printf("Nice.\n");
        } else if (random_number == 13) {
            printf("Unlucky number, better take a snapshot!\n");
            print_snapshots();
        }

        sleep(1);
    }

    return 0;
}