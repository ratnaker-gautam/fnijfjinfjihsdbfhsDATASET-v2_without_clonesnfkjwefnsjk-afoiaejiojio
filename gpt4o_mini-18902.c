//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: genius
#include <stdio.h>
#include <string.h>

void explore_forest(char *path, int depth);

int main() {
    printf("Welcome to the Mystic Forest Adventure!\n");
    printf("You are standing at the edge of a mystical forest.\n");
    
    explore_forest("", 0);
    
    printf("Thank you for playing!\n");
    
    return 0;
}

void explore_forest(char *path, int depth) {
    char choice[10];
    
    // Print the current path taken
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("You are at: %s\n", path);
    printf("What do you want to do next? (enter 'left', 'right', or 'back' to return): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;  // Remove trailing newline

    // Recursive path exploration
    if (strcmp(choice, "left") == 0) {
        // Exploring the left path
        char new_path[100];
        snprintf(new_path, sizeof(new_path), "%sleft ", path);
        explore_forest(new_path, depth + 1);
    } else if (strcmp(choice, "right") == 0) {
        // Exploring the right path
        char new_path[100];
        snprintf(new_path, sizeof(new_path), "%sright ", path);
        explore_forest(new_path, depth + 1);
    } else if (strcmp(choice, "back") == 0) {
        // Returning to the previous path
        if (depth > 0) {
            printf("You returned to: %s\n", path);
            return;
        } else {
            printf("You are at the starting point, you cannot go back.\n");
            explore_forest(path, depth);
        }
    } else {
        // Invalid choice handling
        printf("Invalid choice! Try 'left', 'right' or 'back'.\n");
        explore_forest(path, depth);
    }
    
    // Leaf node scenario when no more decisions are available
    if (depth >= 3) {
        printf("You've ventured deep into the forest and found a hidden treasure!\n");
        return;
    }
}