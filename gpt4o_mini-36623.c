//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 30

typedef struct Location {
    char name[MAX_NAME_LENGTH];
    int visited;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

void initialize_locations() {
    strcpy(locations[0].name, "Ruined City Center");
    strcpy(locations[1].name, "Abandoned Subway Station");
    strcpy(locations[2].name, "Overgrown Park");
    strcpy(locations[3].name, "Forgotten Library");
    strcpy(locations[4].name, "Radioactive Wasteland");
    strcpy(locations[5].name, "Survivor Camp");
    strcpy(locations[6].name, "Desolate Factory");
    strcpy(locations[7].name, "Crumbling Fortress");
    strcpy(locations[8].name, "Silent Hills");
    strcpy(locations[9].name, "Last Haven");

    location_count = 10;
    for (int i = 0; i < location_count; i++) {
        locations[i].visited = 0; // not visited
    }
}

void display_location(int index) {
    if (index < 0 || index >= location_count) {
        printf("Location not found.\n");
        return;
    }
    printf("You are at: %s\n", locations[index].name);
    locations[index].visited = 1; // mark as visited
}

void explore(int current_index) {
    char choice;
    printf("\nWhat will you do? (e: explore, q: quit): ");
    scanf(" %c", &choice);

    if (choice == 'q') {
        printf("You chose to quit your exploration.\n");
        return;
    }

    if (choice == 'e') {
        if (current_index < location_count - 1) {
            explore(current_index + 1);
        } else {
            printf("You have reached the end of your journey.\n");
        }
        return;
    }

    printf("Invalid choice. Try again.\n");
    explore(current_index);
}

void print_visited() {
    printf("\nLocations visited:\n");
    for (int i = 0; i < location_count; i++) {
        if (locations[i].visited) {
            printf("- %s\n", locations[i].name);
        }
    }
}

int main() {
    initialize_locations();
    printf("Welcome to the post-apocalyptic world!\n");
      
    int starting_location = 0;
    display_location(starting_location);
    explore(starting_location);
    print_visited();

    printf("As you look back at the locations you've encountered, a sense of dread weighs on you...\n");
    printf("Will humanity ever rise again from the ashes?\n");
    
    return 0;
}