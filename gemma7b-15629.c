//Gemma-7B DATASET v1.0 Category: Data mining ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to preprocess the data
void preprocess_data(char *data)
{
    // Remove all special characters from the data
    char *ptr = data;
    while (*ptr)
    {
        if (*ptr != 'a' && *ptr != 'A' && *ptr != ' ' && *ptr != ',')
        {
            *ptr = '\0';
        }
        ptr++;
    }

    // Convert the data to lowercase
    ptr = data;
    while (*ptr)
    {
        *ptr = tolower(*ptr);
        ptr++;
    }

    // Normalize the data
    char *p = data;
    char *q = data;
    while (*p)
    {
        int count = 0;
        while (*q && *q == *p)
        {
            q++;
            count++;
        }
        *p = (char)(count / 2) + 'a';
        p++;
    }
}

// Function to find the frequent items
void find_frequent_items(char *data)
{
    // Create a hash table to store the frequent items
    int hash_table[26] = {0};

    // Iterate over the data and count the occurrences of each item
    char *ptr = data;
    while (*ptr)
    {
        hash_table[*ptr]++;
        ptr++;
    }

    // Find the items that occur more than the threshold
    int threshold = 5;
    for (int i = 0; i < 26; i++)
    {
        if (hash_table[i] > threshold)
        {
            printf("%c occurs %d times\n", i + 'a', hash_table[i]);
        }
    }
}

int main()
{
    char data[] = "This is a sample text, with many repeated words. The words are: the, a, is, a, and, the.";

    preprocess_data(data);
    find_frequent_items(data);

    return 0;
}