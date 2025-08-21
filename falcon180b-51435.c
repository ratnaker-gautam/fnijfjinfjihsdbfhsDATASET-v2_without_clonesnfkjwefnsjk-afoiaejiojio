//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_EVENTS 1000
#define THRESHOLD 0.5

struct event {
    int type;
    int value;
    double timestamp;
};

double calculate_distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    int event_count = 0;
    struct event events[MAX_EVENTS];

    while (1) {
        struct event new_event;
        new_event.type = rand() % 2; // 0 for normal, 1 for anomaly
        new_event.value = rand() % 50 + 1; // random value between 1 and 50
        new_event.timestamp = time(NULL);

        if (event_count >= MAX_EVENTS) {
            printf("Event buffer is full.\n");
            break;
        }

        events[event_count] = new_event;
        event_count++;
    }

    int anomaly_count = 0;
    for (int i = 0; i < event_count; i++) {
        struct event current_event = events[i];
        if (current_event.type == 1) { // anomaly
            anomaly_count++;
        }
    }

    double anomaly_ratio = (double)anomaly_count / event_count;
    if (anomaly_ratio >= THRESHOLD) {
        printf("Anomaly detected!\n");
    } else {
        printf("No anomalies detected.\n");
    }

    return 0;
}