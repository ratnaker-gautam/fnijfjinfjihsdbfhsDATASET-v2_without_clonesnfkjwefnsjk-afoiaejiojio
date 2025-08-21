//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAPTERS 10
#define MAX_CHAPTER_LENGTH 500

void displayMenu() {
    printf("=== Welcome to the Fantastic C eBook Reader! ===\n");
    printf("1. Read next chapter\n");
    printf("2. Go back a chapter\n");
    printf("3. List all chapters\n");
    printf("4. Exit (But why would you?)\n");
    printf("================================================\n");
}

void loadChapters(char chapters[MAX_CHAPTERS][MAX_CHAPTER_LENGTH]) {
    // Each chapter is filled with silly text
    strcpy(chapters[0], "Chapter 1: The Mysterious Beginnings of a C Programmer\nOnce upon a time in a land filled with pointers...");
    strcpy(chapters[1], "Chapter 2: The Great Debugging Adventure\nAnd thus they embarked on a quest to find the elusive bug...");
    strcpy(chapters[2], "Chapter 3: The Adventures of Memory Management\nBeware the dreaded memory leak, it can haunt you forever...");
    strcpy(chapters[3], "Chapter 4: Love in the Time of Segfaults\n'Your heart is like a null pointer,' they said, 'dangerous but intriguing!'");
    strcpy(chapters[4], "Chapter 5: A Day in the Life of an Infinite Loop\nIt was a day like any other, except it wouldn't end...");
    strcpy(chapters[5], "Chapter 6: The Conditional Love Story\nThey lived happily ever after until the condition became false...");
    strcpy(chapters[6], "Chapter 7: The Binary Search of Happiness\nSearching for joy, but only finding less than and greater than...");
    strcpy(chapters[7], "Chapter 8: The Tangled Web of Threads\nIt was a race against time and concurrency, who would finish first?");
    strcpy(chapters[8], "Chapter 9: The Exception handling\nWhen life gives you exceptions, catch them and keep going!");
    strcpy(chapters[9], "Chapter 10: The Final Compile\nThe end of our journey, but the start of many compilation errors...");
}

void displayChapter(const char *chapter) {
    printf("%s\n", chapter);
    printf("Press Enter to continue...\n");
    getchar(); // Wait for user to press enter
}

int main() {
    char chapters[MAX_CHAPTERS][MAX_CHAPTER_LENGTH];
    loadChapters(chapters);
    
    int currentChapter = 0;
    int running = 1;

    while (running) {
        displayMenu();
        printf("Select an option: ");
        
        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("Oops! That's not a valid option. Can you read? Try again.\n");
            while (getchar() != '\n'); // Clear the buffer
            continue;
        }

        // Clear the input buffer
        while (getchar() != '\n');
        
        switch (choice) {
            case 1:
                if (currentChapter < MAX_CHAPTERS) {
                    displayChapter(chapters[currentChapter]);
                    currentChapter++;
                    if (currentChapter >= MAX_CHAPTERS) {
                        printf("Congratulations! You have reached the end of the book!\n");
                        running = 0; // End reading
                    }
                }
                break;
                
            case 2:
                if (currentChapter > 0) {
                    currentChapter--;
                    displayChapter(chapters[currentChapter]);
                } else {
                    printf("You're at the beginning! You can't go back any further! Try moving forward.\n");
                }
                break;
                
            case 3:
                printf("Chapters in this book:\n");
                for (int i = 0; i < MAX_CHAPTERS; i++) {
                    printf(" - %s\n", chapters[i]);
                }
                printf("Pick a number between 1 and %d to read a chapter!\n", MAX_CHAPTERS);
                break;
                
            case 4:
                printf("Ahh, but the story isn't over yet! Come back soon!\n");
                running = 0; // Exit program
                break;
                
            default:
                printf("Invalid choice! Try again, brave reader.\n");
        }
    }
    
    return 0;
}