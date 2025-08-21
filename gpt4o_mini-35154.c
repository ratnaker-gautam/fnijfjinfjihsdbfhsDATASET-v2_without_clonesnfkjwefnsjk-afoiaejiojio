//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 100
#define MAX_MEMBERS 100
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char message[MAX_MESSAGE_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int memberCount;
} Community;

// Function prototypes
void addMember(Community *community, const char *name, int age, const char *message);
void displayMembers(const Community *community);
void romanticAerogram(const char *message, const char *to, const char *from);
void hangOurHearts(int count);

int main() {
    Community community = { .memberCount = 0 };

    // Welcome note
    printf("Welcome to the Community of Eternal Affection!\n");
    printf("Where hearts are full and spirits soar, let us create beautiful messages together.\n");

    // Adding members
    addMember(&community, "Juliet", 22, "Oh, Romeo, how I wish to be in thine embrace.");
    addMember(&community, "Romeo", 24, "My Juliet, my heart beats but for you.");
    addMember(&community, "Orpheus", 30, "Songs of love echo in the chambers of my soul.");
    addMember(&community, "Eurydice", 28, "Though I wander, our love is eternal, beyond time and space.");
    
    // Displaying romantic members
    displayMembers(&community);

    // Sending a romantic calendar
    romanticAerogram("You are the melody in my heart!", "Juliet", "Orpheus");

    // A poetic adventure
    hangOurHearts(5);
    
    return 0;
}

void addMember(Community *community, const char *name, int age, const char *message) {
    if (community->memberCount < MAX_MEMBERS) {
        Member *member = &community->members[community->memberCount++];
        strncpy(member->name, name, MAX_NAME_LENGTH);
        member->age = age;
        strncpy(member->message, message, MAX_MESSAGE_LENGTH);
    }
}

void displayMembers(const Community *community) {
    printf("\n** Our Beloved Members **\n");
    for (int i = 0; i < community->memberCount; i++) {
        printf("%s, age %d, declares: \"%s\"\n", 
                community->members[i].name, 
                community->members[i].age, 
                community->members[i].message);
    }
    printf("*************************\n");
}

void romanticAerogram(const char *message, const char *to, const char *from) {
    printf("\n--- Sending an Aerogram ---\n");
    printf("From: %s\n", from);
    printf("To: %s\n", to);
    printf("Message: \"%s\"\n", message);
    printf("--------------------------\n");
}

void hangOurHearts(int count) {
    printf("\n--- Hanging our hearts in the sky ---\n");
    for (int i = 0; i < count; i++) {
        printf("❤️ Heart %d is hanging beautifully in the heavens!\n", i + 1);
    }
    printf("Our love creates constellations in the night sky!\n");
}