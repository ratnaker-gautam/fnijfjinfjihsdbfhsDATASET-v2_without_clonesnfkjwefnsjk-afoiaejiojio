//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

#define MAX_SIZE 1000
#define MAX_EVENTS 10
#define MAX_EVENTS_SIZE 1000

typedef struct event{
    char *event_name;
    time_t timestamp;
}event_t;

event_t events[MAX_EVENTS];
int num_events;

void add_event(char *event_name){
    if(num_events >= MAX_EVENTS){
        printf("Error: Maximum number of events reached.\n");
        return;
    }
    events[num_events].event_name = strdup(event_name);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events(){
    printf("Events:\n");
    for(int i=0;i<num_events;i++){
        printf("%s - %s\n",events[i].event_name,ctime(&events[i].timestamp));
    }
}

void clear_events(){
    for(int i=0;i<num_events;i++){
        free(events[i].event_name);
        events[i].event_name = NULL;
        events[i].timestamp = 0;
    }
    num_events = 0;
}

int main(){
    srand(time(NULL));
    add_event("Intrusion detected");
    add_event("Login failed");
    add_event("File accessed");
    print_events();
    clear_events();
    print_events();
    return 0;
}