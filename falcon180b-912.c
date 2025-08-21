//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: detailed
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_EVENTS 100
#define MAX_LENGTH 50

typedef struct{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

typedef struct{
    Time time;
    char event[MAX_LENGTH];
} Event;

void addEvent(Event events[], int *size, Time time, char event[MAX_LENGTH]){
    events[*size].time = time;
    strcpy(events[*size].event, event);
    (*size)++;
}

void printEvents(Event events[], int size){
    for(int i=0; i<size; i++){
        printf("Event %d: %s\n", i+1, events[i].event);
        printf("Time: %d-%d-%d %d:%d:%d\n", events[i].time.year, events[i].time.month, events[i].time.day, events[i].time.hour, events[i].time.minute, events[i].time.second);
        printf("\n");
    }
}

int main(){
    Event events[MAX_EVENTS];
    int size = 0;
    Time currentTime = {2021, 11, 25, 12, 0, 0}; //Starting time

    addEvent(events, &size, currentTime, "Starting the Time Travel Simulator");

    while(1){
        printf("Current Time: %d-%d-%d %d:%d:%d\n", currentTime.year, currentTime.month, currentTime.day, currentTime.hour, currentTime.minute, currentTime.second);
        printf("Enter an event (up to %d characters): ", MAX_LENGTH-1);
        scanf("%[^\n]", events[size].event);
        getchar();

        if(strcmp(events[size].event, "Travel to the past") == 0){
            currentTime.year -= 10;
            currentTime.month -= 6;
            currentTime.day -= 25;
        }
        else if(strcmp(events[size].event, "Travel to the future") == 0){
            currentTime.year += 10;
            currentTime.month += 6;
            currentTime.day += 25;
        }
        else if(strcmp(events[size].event, "Exit") == 0){
            break;
        }
        else{
            printf("Invalid event\n");
            continue;
        }

        addEvent(events, &size, currentTime, events[size].event);
    }

    printf("\nTime Travel Simulation Ended\n");
    printEvents(events, size);

    return 0;
}