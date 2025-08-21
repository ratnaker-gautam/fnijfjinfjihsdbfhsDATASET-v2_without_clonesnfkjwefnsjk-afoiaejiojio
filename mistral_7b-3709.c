//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//--- Enigma Machine ------------------------------------------------------
#define MAX_EVENTS 10
#define EVENT_SIZE 100

typedef struct _event {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int head = 0, tail = 0;

void rotate_left(int *array, int size) {
    int i;
    int first = array[0];

    for (i = 0; i < size - 1; i++) {
        array[i] = array[i + 1];
    }

    array[size - 1] = first;
}

//--- Event Logger --------------------------------------------------------
void log_event(char *event_message) {
    if ((head + 1) % MAX_EVENTS == tail) {
        printf("Event Log: Overflow!\n");
        return;
    }

    strcpy(events[head].message, event_message);
    events[head].timestamp = time(NULL);
    head++;
}

void print_events() {
    int i;

    printf("Event Log:\n");

    if (head <= tail) {
        printf("Event Log: Underflow!\n");
        return;
    }

    for (i = head; i != tail; i = (i - 1 + MAX_EVENTS) % MAX_EVENTS) {
        printf("[%s] %s (%s)\n", ctime(&events[i].timestamp), events[i].message, "ENIGMA");
    }

    rotate_left(events, MAX_EVENTS);
}

//--- Alan Turing Style Event Types -----------------------------------------
#define TYPE_ALICE "ALICE"
#define TYPE_BOB "BOB"
#define TYPE_CHARLIE "CHARLIE"
#define TYPE_DAVIS "DAVIS"
#define TYPE_EVE "EVE"

//--- Main Program --------------------------------------------------------
int main() {
    log_event("ENIGMA: Initiating Event Logging System.");

    //--- Event 1: ALICE sends a secret message. --------------------------
    log_event("ENIGMA: [ALICE] Sending message: 'The meeting is tonight at 7pm.'.");

    //--- Event 2: BOB intercepts the message. ----------------------------
    log_event("ENIGMA: [BOB] Intercepted message: 'The meeting is tonight at 7pm.'.");

    //--- Event 3: CHARLIE decrypts the message. --------------------------
    log_event("ENIGMA: [CHARLIE] Decrypted message: 'The meeting is tonight at 7pm.'.");

    //--- Event 4: DAVIS arrives at the meeting place. ---------------------
    log_event("ENIGMA: [DAVIS] Arrived at the meeting place.");

    //--- Event 5: EVE tries to eavesdrop. ----------------------------------
    log_event("ENIGMA: [EVE] Attempting to eavesdrop on the meeting.");

    print_events();

    return 0;
}