//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOKINGS 10
#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    int start_time;
    int duration;
} Booking;

void add_booking(Booking *bookings, int num_bookings, char *name, int start_time, int duration) {
    if (num_bookings < MAX_BOOKINGS) {
        strcpy(bookings[num_bookings].name, name);
        bookings[num_bookings].start_time = start_time;
        bookings[num_bookings].duration = duration;
        num_bookings++;
    } else {
        printf("Maximum number of bookings reached.\n");
    }
}

void remove_booking(Booking *bookings, int num_bookings, char *name) {
    for (int i = 0; i < num_bookings; i++) {
        if (strcmp(bookings[i].name, name) == 0) {
            for (int j = i; j < num_bookings - 1; j++) {
                bookings[j] = bookings[j + 1];
            }
            num_bookings--;
            break;
        }
    }
}

void print_bookings(Booking *bookings, int num_bookings) {
    for (int i = 0; i < num_bookings; i++) {
        printf("%s %d-%d\n", bookings[i].name, bookings[i].start_time, bookings[i].start_time + bookings[i].duration);
    }
}

int main() {
    srand(time(0));
    Booking bookings[MAX_BOOKINGS];
    int num_bookings = 0;

    char names[MAX_BOOKINGS][MAX_LENGTH];
    int start_times[MAX_BOOKINGS];
    int durations[MAX_BOOKINGS];

    printf("Enter names (separated by spaces):\n");
    for (int i = 0; i < MAX_BOOKINGS; i++) {
        fgets(names[i], MAX_LENGTH, stdin);
        char *name = strtok(names[i], " ");
        while (name!= NULL) {
            add_booking(bookings, num_bookings, name, 0, 0);
            name = strtok(NULL, " ");
        }
        num_bookings++;
    }

    printf("Enter start times (separated by spaces):\n");
    for (int i = 0; i < MAX_BOOKINGS; i++) {
        fgets(names[i], MAX_LENGTH, stdin);
        char *name = strtok(names[i], " ");
        while (name!= NULL) {
            int start_time = atoi(name);
            add_booking(bookings, num_bookings, name, start_time, 0);
            name = strtok(NULL, " ");
        }
        num_bookings++;
    }

    printf("Enter durations (separated by spaces):\n");
    for (int i = 0; i < MAX_BOOKINGS; i++) {
        fgets(names[i], MAX_LENGTH, stdin);
        char *name = strtok(names[i], " ");
        while (name!= NULL) {
            int duration = atoi(name);
            add_booking(bookings, num_bookings, name, 0, duration);
            name = strtok(NULL, " ");
        }
        num_bookings++;
    }

    printf("Bookings:\n");
    print_bookings(bookings, num_bookings);

    printf("Remove %s? (y/n): ", names[0]);
    char answer;
    scanf("%c", &answer);
    if (answer == 'y') {
        remove_booking(bookings, num_bookings, names[0]);
    }

    printf("Bookings:\n");
    print_bookings(bookings, num_bookings);

    return 0;
}