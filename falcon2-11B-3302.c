//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to search for a keyword in a file
void searchKeyword(char* fileName, char* keyword)
{
    // Open the file
    FILE* file = fopen(fileName, "r");
    
    // If the file is not opened, print an error message and exit
    if (file == NULL)
    {
        printf("Error opening the file %s\n", fileName);
        exit(1);
    }
    
    // Read the file line by line
    char line[1000];
    while (fgets(line, sizeof(line), file))
    {
        // Remove the newline character from the end of the line
        line[strcspn(line, "\n")] = '\0';
        
        // Check if the keyword is present in the line
        if (strstr(line, keyword))
        {
            // Print the line if the keyword is present
            printf("%s\n", line);
        }
    }
    
    // Close the file
    fclose(file);
}

int main()
{
    // Prompt the user to enter the file name
    printf("Enter the file name: ");
    char fileName[100];
    fgets(fileName, sizeof(fileName), stdin);
    
    // Prompt the user to enter the keyword
    printf("Enter the keyword: ");
    char keyword[100];
    fgets(keyword, sizeof(keyword), stdin);
    
    // Call the searchKeyword function
    searchKeyword(fileName, keyword);
    
    return 0;
}