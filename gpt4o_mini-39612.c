//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOT_OPTIONS 10
#define MAX_OPTION_LENGTH 50

typedef struct {
    char name[MAX_OPTION_LENGTH];
    int priority;
} BootOption;

typedef struct {
    BootOption options[MAX_BOOT_OPTIONS];
    int count;
} BootMenu;

void initialize_boot_menu(BootMenu *menu) {
    menu->count = 0;
}

void add_boot_option(BootMenu *menu, const char *name, int priority) {
    if (menu->count < MAX_BOOT_OPTIONS) {
        strncpy(menu->options[menu->count].name, name, MAX_OPTION_LENGTH);
        menu->options[menu->count].priority = priority;
        menu->count++;
    } else {
        printf("Error: Boot menu is full. Cannot add more options.\n");
    }
}

void sort_boot_options(BootMenu *menu) {
    for (int i = 0; i < menu->count - 1; i++) {
        for (int j = i + 1; j < menu->count; j++) {
            if (menu->options[i].priority < menu->options[j].priority) {
                BootOption temp = menu->options[i];
                menu->options[i] = menu->options[j];
                menu->options[j] = temp;
            }
        }
    }
}

void display_boot_menu(const BootMenu *menu) {
    printf("Available Boot Options:\n");
    for (int i = 0; i < menu->count; i++) {
        printf(" %d. %s (Priority: %d)\n", i + 1, menu->options[i].name, menu->options[i].priority);
    }
}

void execute_boot_option(const BootMenu *menu, int choice) {
    if (choice < 1 || choice > menu->count) {
        printf("Invalid choice. Please select a valid boot option.\n");
    } else {
        printf("Booting option: %s...\n", menu->options[choice - 1].name);
        sleep(1); // Simulate boot time
        printf("Boot process for '%s' completed.\n", menu->options[choice - 1].name);
    }
}

int main() {
    BootMenu bootMenu;
    int choice;

    initialize_boot_menu(&bootMenu);
    
    add_boot_option(&bootMenu, "Linux", 3);
    add_boot_option(&bootMenu, "Windows", 2);
    add_boot_option(&bootMenu, "Ubuntu", 5);
    add_boot_option(&bootMenu, "Fedora", 4);
    add_boot_option(&bootMenu, "MacOS", 1);

    sort_boot_options(&bootMenu);
    
    while (1) {
        display_boot_menu(&bootMenu);

        printf("Select a boot option (1-%d) or 0 to exit: ", bootMenu.count);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting boot optimizer. Goodbye!\n");
            break;
        }

        execute_boot_option(&bootMenu, choice);
    }

    return 0;
}