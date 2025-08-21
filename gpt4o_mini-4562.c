//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Structure to represent a dictionary entry
typedef struct {
    char word[30];
    char definition[100];
} DictionaryEntry;

// Function prototypes
void initializeDictionary(DictionaryEntry *dict, int size);
void insertDictionaryEntry(DictionaryEntry *dict, int *count, const char *word, const char *definition);
int binarySearchDictionary(DictionaryEntry *dict, int count, const char *word);
void displayDefinition(DictionaryEntry *dict, int index);
void sortDictionary(DictionaryEntry *dict, int count);
void displayDictionary(DictionaryEntry *dict, int count);

int main() {
    DictionaryEntry dictionary[MAX_SIZE];
    int count = 0;

    // Initialize the dictionary
    initializeDictionary(dictionary, MAX_SIZE);

    // Insert entries into the dictionary
    insertDictionaryEntry(dictionary, &count, "apple", "A fruit that is typically round and red, green, or yellow.");
    insertDictionaryEntry(dictionary, &count, "banana", "A long curved fruit that grows in clusters and has soft pulpy flesh and yellow skin when ripe.");
    insertDictionaryEntry(dictionary, &count, "grape", "A small, sweet fruit that grows in bunches on vines.");
    insertDictionaryEntry(dictionary, &count, "orange", "A round juicy citrus fruit with a tough bright reddish-yellow rind.");
    insertDictionaryEntry(dictionary, &count, "kiwi", "A small, brownish fruit with bright green flesh and tiny black seeds.");

    // Sort the dictionary to prepare for binary search
    sortDictionary(dictionary, count);

    // Display the sorted dictionary
    displayDictionary(dictionary, count);

    // Prompt user for a word to search
    char searchWord[30];
    printf("\nEnter a word to search for its definition: ");
    scanf("%s", searchWord);

    // Perform binary search
    int index = binarySearchDictionary(dictionary, count, searchWord);
    
    if (index != -1) {
        displayDefinition(dictionary, index);
    } else {
        printf("The word '%s' was not found in the dictionary.\n", searchWord);
    }

    return 0;
}

// Initialize the dictionary with empty entries
void initializeDictionary(DictionaryEntry *dict, int size) {
    for (int i = 0; i < size; i++) {
        strcpy(dict[i].word, "");
        strcpy(dict[i].definition, "");
    }
}

// Insert a new entry into the dictionary
void insertDictionaryEntry(DictionaryEntry *dict, int *count, const char *word, const char *definition) {
    if (*count >= MAX_SIZE) {
        printf("Dictionary is full. Cannot insert new entry.\n");
        return;
    }
    
    strcpy(dict[*count].word, word);
    strcpy(dict[*count].definition, definition);
    (*count)++;
}

// Sort the dictionary entries in alphabetical order
void sortDictionary(DictionaryEntry *dict, int count) {
    DictionaryEntry temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(dict[j].word, dict[j + 1].word) > 0) {
                temp = dict[j];
                dict[j] = dict[j + 1];
                dict[j + 1] = temp;
            }
        }
    }
}

// Perform binary search to find the index of a word
int binarySearchDictionary(DictionaryEntry *dict, int count, const char *word) {
    int left = 0;
    int right = count - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Check if the word is present at mid
        int result = strcmp(word, dict[mid].word);
        
        if (result == 0) {
            return mid; // Word found
        }
        if (result < 0) {
            right = mid - 1; // Search in the left half
        } else {
            left = mid + 1; // Search in the right half
        }
    }
    return -1; // Word not found
}

// Display the definition of the word at the given index
void displayDefinition(DictionaryEntry *dict, int index) {
    printf("Definition of '%s': %s\n", dict[index].word, dict[index].definition);
}

// Display the entire dictionary
void displayDictionary(DictionaryEntry *dict, int count) {
    printf("\nDictionary entries:\n");
    for (int i = 0; i < count; i++) {
        printf("Word: %s, Definition: %s\n", dict[i].word, dict[i].definition);
    }
}