//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
// Retro Digital Diary - C Edition

#include <stdio.h>
#include <string.h>
#include <time.h>

// Define constants and variables
#define DIARY_SIZE 1000
#define MAX_ENTRY_LENGTH 256
#define DATE_FORMAT "%d-%m-%Y"

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry_t;

// Function prototypes
void init_diary(void);
void add_entry(const char* date, const char* entry);
void display_diary(void);

// Global variables
diary_entry_t diary[DIARY_SIZE];
int curr_index = 0;

// Functions

// Initialize diary
void init_diary(void) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

// Add new entry
void add_entry(const char* date, const char* entry) {
    int index = curr_index % DIARY_SIZE;
    strcpy(diary[index].date, date);
    strcpy(diary[index].entry, entry);
    curr_index++;
}

// Display diary
void display_diary(void) {
    int i;
    for (i = 0; i < curr_index; i++) {
        printf("[%s] %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    init_diary();

    // Add entries
    add_entry("01-01-2022", "First digital diary entry!");
    add_entry("02-02-2022", "Second entry with some emojis😊👍");
    add_entry("03-03-2022", "Third entry with a longer description 📝💻");

    // Display diary
    display_diary();

    return 0;
}