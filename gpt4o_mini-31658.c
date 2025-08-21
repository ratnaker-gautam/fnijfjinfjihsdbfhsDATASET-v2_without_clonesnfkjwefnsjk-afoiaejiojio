//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 5
#define MAX_DECADES 10

typedef struct {
    int year;
    char events[MAX_EVENTS][100];
} Decade;

void initialize_decades(Decade decades[]) {
    // 1960s
    decades[0].year = 1960;
    strcpy(decades[0].events[0], "1960: The U.S. enters the space race.");
    strcpy(decades[0].events[1], "1963: Martin Luther King Jr. delivers his 'I Have a Dream' speech.");
    strcpy(decades[0].events[2], "1969: Apollo 11 lands the first humans on the Moon.");
    strcpy(decades[0].events[3], "1964: The Civil Rights Act is passed.");
    strcpy(decades[0].events[4], "1965: The Vietnam War escalates.");

    // 1970s
    decades[1].year = 1970;
    strcpy(decades[1].events[0], "1971: The first microprocessor is invented.");
    strcpy(decades[1].events[1], "1973: The U.S. withdraws from Vietnam.");
    strcpy(decades[1].events[2], "1977: Star Wars premieres.");
    strcpy(decades[1].events[3], "1974: Watergate scandal leads to Nixon's resignation.");
    strcpy(decades[1].events[4], "1979: The Iran Hostage Crisis begins.");

    // 1980s
    decades[2].year = 1980;
    strcpy(decades[2].events[0], "1981: The first space shuttle, Columbia, is launched.");
    strcpy(decades[2].events[1], "1989: The Berlin Wall falls.");
    strcpy(decades[2].events[2], "1984: The launch of the first Apple Macintosh.");
    strcpy(decades[2].events[3], "1985: The Live Aid concert raises funds for famine relief.");
    strcpy(decades[2].events[4], "1986: The Chernobyl disaster occurs.");

    // 1990s
    decades[3].year = 1990;
    strcpy(decades[3].events[0], "1991: The Soviet Union collapses.");
    strcpy(decades[3].events[1], "1994: Nelson Mandela is elected President of South Africa.");
    strcpy(decades[3].events[2], "1998: Google is founded.");
    strcpy(decades[3].events[3], "1995: The first version of the Java programming language is released.");
    strcpy(decades[3].events[4], "1999: The Y2K threat causes global concern.");

    // 2000s
    decades[4].year = 2000;
    strcpy(decades[4].events[0], "2001: September 11 attacks on the United States.");
    strcpy(decades[4].events[1], "2004: Facebook is launched.");
    strcpy(decades[4].events[2], "2008: Barack Obama is elected as the first African-American President.");
    strcpy(decades[4].events[3], "2007: The first iPhone is released.");
    strcpy(decades[4].events[4], "2009: Bitcoin is introduced as a digital currency.");

    // 2010s
    decades[5].year = 2010;
    strcpy(decades[5].events[0], "2011: The Occupy Wall Street movement begins.");
    strcpy(decades[5].events[1], "2014: The rise of the Islamic State in Iraq and Syria.");
    strcpy(decades[5].events[2], "2016: The United Kingdom votes to leave the EU.");
    strcpy(decades[5].events[3], "2017: The #MeToo movement gains traction.");
    strcpy(decades[5].events[4], "2019: Global climate strikes mobilize youth.");

    // 2020s
    decades[6].year = 2020;
    strcpy(decades[6].events[0], "2020: COVID-19 pandemic reshapes daily life.");
    strcpy(decades[6].events[1], "2021: Vaccines are developed at record speed.");
    strcpy(decades[6].events[2], "2022: Russia invades Ukraine.");
    strcpy(decades[6].events[3], "2023: Ongoing global climate crisis discussions.");
    strcpy(decades[6].events[4], "2023: Advancements in AI push boundaries of technology.");

    // Additional decades for fun
    decades[7].year = 1930; // For exploring older events 
    strcpy(decades[7].events[0], "1930: The Great Depression begins.");
    strcpy(decades[7].events[1], "1939: World War II begins.");
    strcpy(decades[7].events[2], "1938: The first Superman comic book is published.");
    strcpy(decades[7].events[3], "1934: The Dust Bowl devastates U.S. agriculture.");
    strcpy(decades[7].events[4], "1936: The Berlin Olympics are held.");

    decades[8].year = 1950; // More historical events 
    strcpy(decades[8].events[0], "1950: The Korean War begins.");
    strcpy(decades[8].events[1], "1954: The Supreme Court's Brown v. Board of Education decision.");
    strcpy(decades[8].events[2], "1957: Sputnik launches the space age.");
    strcpy(decades[8].events[3], "1955: Rosa Parks' refusal to give up her bus seat.");
    strcpy(decades[8].events[4], "1959: Barbie is introduced as a toy.");

    decades[9].year = 2023; // Present year
    strcpy(decades[9].events[0], "2023: Climate change is the number one global issue.");
    strcpy(decades[9].events[1], "2023: Major advancements in quantum computing.");
    strcpy(decades[9].events[2], "2023: Space tourism grows in popularity.");
    strcpy(decades[9].events[3], "2023: Global conversations about renewable energy.");
    strcpy(decades[9].events[4], "2023: Innovations in biotechnology continue to evolve.");
}

void display_decade(Decade decade) {
    printf("\nExploring the decade of %d...\n\n", decade.year);
    for (int i = 0; i < MAX_EVENTS; i++) {
        printf("%s\n", decade.events[i]);
    }
}

int main() {
    Decade decades[MAX_DECADES];
    initialize_decades(decades);
    
    int choice = 0;
    
    printf("Welcome to the Time Travel Simulator!\n");
    printf("Choose a decade to explore:\n");
    
    for (int i = 0; i < MAX_DECADES; i++) {
        printf("%d. %d's\n", i + 1, decades[i].year);
    }
    
    printf("Enter your choice (1-%d): ", MAX_DECADES);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > MAX_DECADES) {
        printf("Invalid choice! Please run the program again.\n");
        return 1;
    }
    
    // Display events from the selected decade
    display_decade(decades[choice - 1]);
    
    printf("\nThank you for using the Time Travel Simulator! See you next time.\n");
    return 0;
}