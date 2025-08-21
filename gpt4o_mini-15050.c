//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_APPS 10
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    int priority;
    int load_time; // in milliseconds
} App;

App app_list[MAX_APPS];
int app_count = 0;

// Function to add a new application to the list
void add_app(const char* name, int priority, int load_time) {
    if (app_count < MAX_APPS) {
        strncpy(app_list[app_count].name, name, NAME_LEN);
        app_list[app_count].priority = priority;
        app_list[app_count].load_time = load_time;
        app_count++;
    } else {
        printf("Cannot add more applications. Max limit reached!\n");
    }
}

// Function to sort applications based on priority
void sort_apps() {
    for (int i = 0; i < app_count - 1; i++) {
        for (int j = 0; j < app_count - i - 1; j++) {
            if (app_list[j].priority < app_list[j + 1].priority) {
                App temp = app_list[j];
                app_list[j] = app_list[j + 1];
                app_list[j + 1] = temp;
            }
        }
    }
}

// Function to boot applications
void boot_apps() {
    // Sort apps first based on priority
    sort_apps();

    printf("Booting applications...\n");
    for (int i = 0; i < app_count; i++) {
        printf("Booting %s with priority %d (Load time: %d ms)...", 
               app_list[i].name, app_list[i].priority, app_list[i].load_time);
        usleep(app_list[i].load_time * 1000); // simulate loading time in microseconds
        printf(" Done!\n");
    }
}

// Function to display the list of applications
void display_apps() {
    printf("\nCurrent Applications:\n");
    for (int i = 0; i < app_count; i++) {
        printf("Name: %s, Priority: %d, Load Time: %d ms\n", 
               app_list[i].name, app_list[i].priority, app_list[i].load_time);
    }
}

int main(int argc, char *argv[]) {
    // Sample applications (in a real scenario, this data could be dynamic)
    add_app("Browser", 5, 300);
    add_app("Email Client", 3, 200);
    add_app("Text Editor", 4, 150);
    add_app("Game", 1, 600);
    add_app("File Manager", 2, 250);

    display_apps();
    boot_apps();

    return 0;
}