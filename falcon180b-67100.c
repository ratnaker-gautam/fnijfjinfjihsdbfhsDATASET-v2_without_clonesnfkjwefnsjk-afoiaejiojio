//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scalable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

//Defining the structure for event logger
typedef struct event{
    char event_type[20];
    char event_description[100];
    time_t timestamp;
}event_t;

//Defining the structure for event logger system
typedef struct event_system{
    int event_count;
    event_t events[100];
}event_system_t;

//Initializing the event system
void initialize_event_system(event_system_t* system){
    system->event_count = 0;
    memset(system->events,0,sizeof(system->events));
}

//Adding an event to the system
void add_event(event_system_t* system,char* event_type,char* event_description){
    if(system->event_count >= 100){
        printf("Event system is full. Cannot add more events.\n");
        return;
    }

    event_t new_event;
    strcpy(new_event.event_type,event_type);
    strcpy(new_event.event_description,event_description);
    new_event.timestamp = time(NULL);

    system->events[system->event_count] = new_event;
    system->event_count++;

    printf("Event added successfully.\n");
}

//Printing all events in the system
void print_events(event_system_t* system){
    if(system->event_count == 0){
        printf("No events in the system.\n");
        return;
    }

    printf("Event log:\n");
    printf("--------------------\n");

    for(int i=0;i<system->event_count;i++){
        printf("Event type: %s\n",system->events[i].event_type);
        printf("Event description: %s\n",system->events[i].event_description);
        printf("Timestamp: %s\n",ctime(&system->events[i].timestamp));
        printf("\n");
    }
}

//Main function
int main(){
    event_system_t event_system;
    initialize_event_system(&event_system);

    add_event(&event_system,"Login","User logged in successfully.");
    add_event(&event_system,"Logout","User logged out.");
    add_event(&event_system,"Error","System encountered an error.");

    print_events(&event_system);

    return 0;
}