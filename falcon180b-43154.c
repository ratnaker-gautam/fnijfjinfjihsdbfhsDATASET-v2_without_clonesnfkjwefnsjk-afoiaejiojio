//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXERCISES 10
#define MAX_DURATION 100

struct exercise {
    char name[50];
    int duration;
};

void print_menu() {
    printf("Fitness Tracker\n");
    printf("1. Add exercise\n");
    printf("2. Start workout\n");
    printf("3. View history\n");
    printf("4. Quit\n");
}

void add_exercise() {
    int i;
    struct exercise workout[MAX_EXERCISES];
    char input[100];

    for(i=0; i<MAX_EXERCISES; i++) {
        if(workout[i].duration == 0) {
            printf("Enter exercise name: ");
            scanf("%s", workout[i].name);
            printf("Enter exercise duration (in seconds): ");
            scanf("%d", &workout[i].duration);
            break;
        }
    }
}

void start_workout() {
    struct exercise workout[MAX_EXERCISES];
    int i, j;
    time_t start_time, end_time;

    for(i=0; i<MAX_EXERCISES; i++) {
        if(workout[i].duration > 0) {
            printf("%s for %d seconds\n", workout[i].name, workout[i].duration);
            time(&start_time);
            for(j=0; j<workout[i].duration; j++) {
                printf("%d\n", j+1);
                sleep(1);
            }
            time(&end_time);
            printf("Completed %s in %d seconds.\n", workout[i].name, difftime(end_time, start_time));
        }
    }
}

void view_history() {
    struct exercise workout[MAX_EXERCISES];
    int i, j;

    printf("Workout history:\n");
    for(i=0; i<MAX_EXERCISES; i++) {
        if(workout[i].duration > 0) {
            printf("%s for %d seconds\n", workout[i].name, workout[i].duration);
        }
    }
}

int main() {
    int choice;
    struct exercise workout[MAX_EXERCISES];

    for(int i=0; i<MAX_EXERCISES; i++) {
        workout[i].duration = 0;
    }

    while(1) {
        print_menu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                add_exercise();
                break;
            case 2:
                start_workout();
                break;
            case 3:
                view_history();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}