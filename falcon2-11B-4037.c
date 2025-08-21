//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_STORIES 3
#define MAX_GUESTS 5

typedef struct {
    char name[100];
    int age;
    char gender;
    int level;
} Guest;

typedef struct {
    char name[100];
    int room;
    int story;
    int level;
} Room;

typedef struct {
    char name[100];
    int story;
    int level;
} Story;

int main() {
    srand(time(NULL));

    // Create rooms
    Room rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Room ");
        sprintf(rooms[i].name + strlen("Room "), "%d", i + 1);
        rooms[i].room = rand() % MAX_STORIES;
        rooms[i].story = rand() % MAX_STORIES;
        rooms[i].level = rand() % 10 + 1;
    }

    // Create guests
    Guest guests[MAX_GUESTS];
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = 'G';
        guests[i].name[1] = 'u';
        guests[i].name[2] = 'e';
        guests[i].name[3] ='s';
        guests[i].name[4] = 't';
        guests[i].name[5] = '\0';
        guests[i].age = rand() % 100 + 18;
        guests[i].gender = rand() % 2 == 0? 'M' : 'F';
        guests[i].level = rand() % 10 + 1;
    }

    // Create stories
    Story stories[MAX_STORIES];
    for (int i = 0; i < MAX_STORIES; i++) {
        stories[i].name[0] = 'S';
        sprintf(stories[i].name + 1, "%d", i + 1);
        stories[i].story = i + 1;
        stories[i].level = rand() % 10 + 1;
    }

    // Print room and guest information
    printf("Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%s - Room %d, Story %d, Level %d\n", rooms[i].name, rooms[i].room, rooms[i].story, rooms[i].level);
    }
    printf("Guests:\n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        printf("%s - Age %d, Gender %s, Level %d\n", guests[i].name, guests[i].age, guests[i].gender == 'M'? "Male" : "Female", guests[i].level);
    }
    printf("Stories:\n");
    for (int i = 0; i < MAX_STORIES; i++) {
        printf("%s - Story %d, Level %d\n", stories[i].name, stories[i].story, stories[i].level);
    }

    return 0;
}