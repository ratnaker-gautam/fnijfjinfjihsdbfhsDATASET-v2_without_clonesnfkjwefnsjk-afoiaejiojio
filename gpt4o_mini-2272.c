//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

// Structure to hold book details
typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

// Function to read a book from a file
int readBook(const char *filename, Book *book) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Read the title
    fgets(book->title, MAX_TITLE_LENGTH, file);
    // Removing the newline character from the title
    book->title[strcspn(book->title, "\n")] = 0;

    // Read the content
    fread(book->content, sizeof(char), MAX_CONTENT_LENGTH - 1, file);
    book->content[MAX_CONTENT_LENGTH - 1] = '\0'; // Null terminate the string

    fclose(file);
    return 0;
}

// Function to display the book
void displayBook(const Book *book) {
    printf("\n****** %s ******\n", book->title);
    printf("%s\n", book->content);
    printf("****** End of %s ******\n\n", book->title);
}

// Function to create a romantic ambiance
void romanticAmbiance() {
    printf("As you delve into the words of your beloved book...\n");
    printf("The world around you fades as you embrace the beauty of literature.\n");
    printf("Take a moment to let the love stories and dream worlds sweep you off your feet.\n");
}

// Function to pause the program
void waitForInput() {
    printf("Press enter to continue...\n");
    while (getchar() != '\n');
}

int main() {
    Book book;
    
    // Romantic opening
    printf("Welcome to the Heartfelt E-Book Reader.\n");
    printf("Where words intertwine with emotions, and love stories bloom.\n");
    romanticAmbiance();

    // Specify the book file
    const char *filename = "romance_book.txt";

    // Read the book
    if (readBook(filename, &book) != 0) {
        return 1; // Exit if there's an error
    }

    // Display the book contents
    displayBook(&book);

    // Wait for user input
    waitForInput();

    // Romantic closing
    printf("Thank you for sharing moments of love and literature with us.\n");
    printf("Remember, every book is a journey, and every journey tells a story.\n");
    romanticAmbiance();

    return 0;
}