//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRLEN 100

// Structure to hold the sorted list of strings
typedef struct {
    char *str;
    size_t len;
} str_t;

// Function to sort the list of strings
void sort_str_list(str_t *list) {
    // Step 1: Create a temporary list of strings
    str_t *temp = calloc(1, sizeof(str_t));
    size_t i, j;

    // Step 2: Loop through the list of strings and insert each
    //          string into the temporary list, sorted by length
    for (i = 0; i < list->len; i++) {
        for (j = 0; j < list->len; j++) {
            if (list[i].len > list[j].len) {
                temp[j].str = list[i].str;
                temp[j].len = list[i].len;
                break;
            }
        }
    }

    // Step 3: Swap the temporary list with the original list
    list->len = temp->len;
    list->str = temp->str;

    // Step 4: Free the temporary list
    free(temp);
}

int main() {
    // Create an array of strings to sort
    char str_arr[5][MAX_STRLEN] = {
        "The quick brown fox",
        "A short and sweet sentence",
        "The big brown bear",
        "A long and winding road",
        "The tiny kitten"
    };

    // Initialize the list of strings
    str_t list[5] = {
        {str_arr[0], strlen(str_arr[0])},
        {str_arr[1], strlen(str_arr[1])},
        {str_arr[2], strlen(str_arr[2])},
        {str_arr[3], strlen(str_arr[3])},
        {str_arr[4], strlen(str_arr[4])}
    };

    // Sort the list of strings
    sort_str_list(list);

    // Print the sorted list of strings
    for (size_t i = 0; i < list->len; i++) {
        printf("%s\n", list[i].str);
    }

    return 0;
}