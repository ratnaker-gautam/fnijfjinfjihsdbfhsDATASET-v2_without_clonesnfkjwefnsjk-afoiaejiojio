//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 100
#define MAX_NAME_LENGTH 50
#define MAX_SKILL_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char skills[MAX_SKILL_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Knight;

Knight knights[MAX_CANDIDATES];
int knight_count = 0;

void parse_resume(const char *resume, Knight *knight) {
    char *line, *save_ptr;
    char *resume_copy = strdup(resume);
    line = strtok_r(resume_copy, "\n", &save_ptr);
    
    // Parse the name (First line)
    if (line != NULL) {
        strncpy(knight->name, line, MAX_NAME_LENGTH - 1);
    }

    // Parse skills (second line)
    line = strtok_r(NULL, "\n", &save_ptr);
    if (line != NULL) {
        strncpy(knight->skills, line, MAX_SKILL_LENGTH - 1);
    }

    // Parse experience (third line)
    line = strtok_r(NULL, "\n", &save_ptr);
    if (line != NULL) {
        strncpy(knight->experience, line, MAX_EXPERIENCE_LENGTH - 1);
    }

    free(resume_copy);
}

void display_knight(const Knight *knight) {
    printf("Knight Name: %s\n", knight->name);
    printf("Skills: %s\n", knight->skills);
    printf("Experience: %s\n", knight->experience);
    printf("--------------------------------------------------\n");
}

void load_resumes() {
    // Sample resumes as the scrolls
    const char *resumes[] = {
        "Sir Lancelot\nSwordsmanship, Horse Riding\n5 years in Camelot",
        "Lady Guinevere\nArchery, Diplomacy\n3 years protector of the realm",
        "Sir Gawain\nCombat Tactics, Shield Defense\n7 years knighted by King Arthur",
        "Sir Bedivere\nLoyalty, Courage\n8 years in the service of the King"
    };
    
    for (int i = 0; i < sizeof(resumes) / sizeof(resumes[0]); ++i) {
        if (knight_count < MAX_CANDIDATES) {
            parse_resume(resumes[i], &knights[knight_count]);
            knight_count++;
        } else {
            printf("The scroll of resumes is full! More knights cannot be added!\n");
            break;
        }
    }
}

void knight_selection() {
    // Display the noble knights
    printf("The following valiant knights have submitted their resumes:\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < knight_count; ++i) {
        display_knight(&knights[i]);
    }
}

int main() {
    // Begin the quest for noble knights
    printf("Welcome to the Realm of Knightly Resumes!\n");
    printf("Gathering the valiant knights' skills and experiences...\n");
    
    load_resumes();
    knight_selection();
    
    printf("The quest is complete. May the strongest knight prevail!\n");

    return 0;
}