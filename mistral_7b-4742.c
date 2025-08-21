//MISTRAL-7B DATASET v1.0 Category: Wireless Network Scanner ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NETWORKS 10
#define MAX_NAME_LENGTH 20
#define DELAY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int signal_strength;
} network_t;

void print_networks(network_t networks[MAX_NETWORKS]) {
    printf("\nCurrent Wireless Networks:\n");
    for (int i = 0; i < MAX_NETWORKS; i++) {
        printf("%s (%d%%)\n", networks[i].name, networks[i].signal_strength);
    }
}

int main() {
    srand(time(NULL));
    network_t networks[MAX_NETWORKS];

    for (int i = 0; i < MAX_NETWORKS; i++) {
        strcpy(networks[i].name, "Network_");
        networks[i].name[i + 5] = 'A' + rand() % 26;
        networks[i].name[i + 6] = 'B' + rand() % 26;
        networks[i].signal_strength = rand() % 101;
    }

    int scan_count = 1;
    while (scan_count == 1) {
        print_networks(networks);
        printf("\nScan complete. Press 1 to scan again or 0 to exit.\n");
        int choice;
        scanf("%d", &choice);
        if (choice == 1) {
            for (int i = 0; i < MAX_NETWORKS; i++) {
                networks[i].signal_strength = rand() % 101;
            }
        } else {
            scan_count = 0;
        }
        delay(DELAY);
    }

    return 0;
}

void delay(int milliseconds) {
    long pause;
    clock_t now, then;

    pause = milliseconds * (CLOCKS_PER_SEC / 1000);

    now = clock();
    while ( (now-then) < pause ) {
        now = clock();
    }
}