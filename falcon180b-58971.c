//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

struct event{
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
};

void add_event(struct event* events, int num_events, char* new_event){
    if(num_events >= MAX_EVENTS){
        printf("Error: Event log is full.\n");
        return;
    }
    strcpy(events[num_events].event, new_event);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events(struct event* events, int num_events){
    printf("Event Log:\n");
    for(int i=0; i<num_events; i++){
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main(){
    struct event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Program started");

    int choice;
    while(1){
        printf("\n1. Add event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice){
            case 1:
                char new_event[MAX_EVENT_LENGTH];
                printf("Enter event: ");
                scanf("%s", new_event);
                add_event(events, num_events, new_event);
                break;
            case 2:
                print_events(events, num_events);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}