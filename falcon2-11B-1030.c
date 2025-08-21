//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <string.h>

// Function to display the eBook's title
void displayTitle(char *title) {
    printf("Title: %s\n", title);
}

// Function to display the eBook's author
void displayAuthor(char *author) {
    printf("Author: %s\n", author);
}

// Function to display the eBook's content
void displayContent(char *content) {
    printf("Content:\n");
    printf("%s\n", content);
}

int main() {
    // Read eBook's title
    char title[100];
    printf("Enter eBook's title: ");
    fgets(title, 100, stdin);
    
    // Remove the newline character from the end of the title
    title[strcspn(title, "\n")] = '\0';
    
    // Display the eBook's title
    displayTitle(title);
    
    // Read eBook's author
    char author[100];
    printf("Enter eBook's author: ");
    fgets(author, 100, stdin);
    
    // Remove the newline character from the end of the author
    author[strcspn(author, "\n")] = '\0';
    
    // Display the eBook's author
    displayAuthor(author);
    
    // Read eBook's content
    char content[100];
    printf("Enter eBook's content: ");
    fgets(content, 100, stdin);
    
    // Remove the newline character from the end of the content
    content[strcspn(content, "\n")] = '\0';
    
    // Display the eBook's content
    displayContent(content);
    
    return 0;
}