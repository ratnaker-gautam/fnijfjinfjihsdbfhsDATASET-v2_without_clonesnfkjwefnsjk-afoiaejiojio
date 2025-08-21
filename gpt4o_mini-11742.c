//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "bird_story.txt"
#define MAX_LINE_LENGTH 256
#define MAX_TITLES 10

typedef struct {
    char title[MAX_LINE_LENGTH];
    char content[MAX_LINE_LENGTH * 5];
} Story;

void write_story_to_file(Story *story);
void print_intro();
void input_story(Story *story);
void print_story_summary(Story *story);

int main() {
    print_intro();

    Story bird_story = { {"The Adventures of Squawk and Flap"}, {0} };
    input_story(&bird_story);
    
    write_story_to_file(&bird_story);
    print_story_summary(&bird_story);

    return 0;
}

void print_intro() {
    printf("===================================\n");
    printf("Welcome to the Birdie Story Creator!\n");
    printf("Squawk and Flap are ready to write...\n");
    printf("Get ready for some feathery fun!\n");
    printf("===================================\n\n");
}

void input_story(Story *story) {
    printf("Squawk: Hey Flap, what should the readers know about our adventures?\n");
    printf("Flap: Uh, let’s tell them about our epic journey... but you start!\n");
    
    printf("Please enter the content of our story (Type 'END' when done):\n");
    
    char line[MAX_LINE_LENGTH];
    while (1) {
        printf("Squawk: ");
        fgets(line, sizeof(line), stdin);
        
        if (strncmp(line, "END", 3) == 0) {
            printf("Flap: That's a wrap! Time to save it!\n");
            break;
        }
        
        // Concatenate lines into the story content while leaving space for formatting.
        strncat(story->content, line, sizeof(story->content) - strlen(story->content) - 1);
    }
}

void write_story_to_file(Story *story) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        fprintf(stderr, "Squawk: Oh no! Can't open the file! Flap, we are doomed!\n");
        exit(1);
    }
    
    fprintf(file, "%s\n\n", story->title);
    fprintf(file, "Contents of the Adventure:\n");
    fprintf(file, "%s\n", story->content);
    
    fclose(file);
    printf("Flap: Success! We wrote our epic adventure to %s!\n", FILENAME);
    printf("Squawk: Let's tell all our friends!\n");
}

void print_story_summary(Story *story) {
    printf("\n===================================\n");
    printf("Here’s the summary of our epic tale:\n");
    printf("Title: %s\n", story->title);
    printf("Content:\n%s\n", story->content);
    printf("===================================\n");
    
    // A funny twist at the end!
    printf("Flap: But do we even know how to read?\n");
    printf("Squawk: Not really, but let’s pretend!\n");
    printf("They'll never know the difference!\n");
    printf("===================================\n");
}