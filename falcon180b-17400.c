//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char *name;
    int duration;
    int calories;
} workout;

workout entries[MAX_ENTRIES];
int num_entries = 0;

void add_workout(char *name, int duration, int calories) {
    entries[num_entries].name = malloc(strlen(name) + 1);
    strcpy(entries[num_entries].name, name);
    entries[num_entries].duration = duration;
    entries[num_entries].calories = calories;
    num_entries++;
}

int main() {
    add_workout("Running", 30, 200);
    add_workout("Swimming", 45, 300);
    add_workout("Biking", 60, 400);

    int choice;
    while(1) {
        printf("1. Add workout\n2. Display workouts\n3. Quit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char name[100];
                int duration, calories;
                printf("Enter workout name: ");
                scanf("%s", name);
                printf("Enter duration (in minutes): ");
                scanf("%d", &duration);
                printf("Enter calories burned: ");
                scanf("%d", &calories);
                add_workout(name, duration, calories);
                break;
            case 2:
                for(int i=0; i<num_entries; i++) {
                    printf("%s - %d minutes - %d calories\n", entries[i].name, entries[i].duration, entries[i].calories);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}