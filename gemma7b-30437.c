//Gemma-7B DATASET v1.0 Category: Firewall ; Style: visionary
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Firewall {
    char buffer[MAX_BUFFER_SIZE];
    int offset;
    int state;
} Firewall;

Firewall firewall;

void firewall_init() {
    firewall.offset = 0;
    firewall.state = 0;
}

int firewall_check(char *data, int data_len) {
    int i = 0;
    int remaining_space = MAX_BUFFER_SIZE - firewall.offset;

    if (remaining_space < data_len) {
        return -1;
    }

    for (i = 0; i < data_len; i++) {
        if (firewall.buffer[firewall.offset] != data[i]) {
            return -1;
        }
        firewall.offset++;
    }

    return 0;
}

int main() {
    firewall_init();

    char data[] = "Hello, world!";
    int data_len = strlen(data);

    if (firewall_check(data, data_len) == 0) {
        printf("Data passed through the firewall!\n");
    } else {
        printf("Data blocked by the firewall.\n");
    }

    return 0;
}