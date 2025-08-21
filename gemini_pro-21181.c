//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
    srand(time(NULL));

    // Conspiracy theories
    char *theories[] = {
        "The moon landing was faked.",
        "9/11 was an inside job.",
        "The government is hiding aliens.",
        "Bigfoot is real.",
        "The Loch Ness Monster is real.",
        "The Bilderberg Group controls the world.",
        "The Illuminati is a real organization.",
        "The CIA killed JFK.",
        "Paul McCartney is dead.",
        "Elvis Presley is still alive.",
        "Area 51 is a secret alien base.",
        "The Bermuda Triangle is a portal to another dimension.",
        "The Vatican is hiding the truth about ancient aliens.",
        "The Pyramids of Giza were built by extraterrestrials.",
        "The Great Wall of China was built to keep out aliens.",
        "The government is using mind control on the population.",
        "Chemtrails are real and they are used to poison the population.",
        "The Earth is flat.",
        "The sun is a hologram.",
        "The government is planning to implant microchips into everyone.",
        "The world is going to end in 2012.",
        "The world is going to end in 2020.",
        "The world is going to end in 2025.",
        "The world is going to end in 2030.",
        "The world is going to end in 2035.",
        "The world is going to end in 2040.",
        "The world is going to end in 2045.",
        "The world is going to end in 2050.",
        "The world is going to end in 2055.",
        "The world is going to end in 2060.",
        "The world is going to end in 2065.",
        "The world is going to end in 2070.",
        "The world is going to end in 2075.",
        "The world is going to end in 2080.",
        "The world is going to end in 2085.",
        "The world is going to end in 2090.",
        "The world is going to end in 2095.",
        "The world is going to end in 2100.",
    };

    // Suspects
    char *suspects[] = {
        "The government",
        "The aliens",
        "The Bilderberg Group",
        "The Illuminati",
        "The CIA",
        "The Vatican",
        "The Freemasons",
        "The Rothschilds",
        "George Soros",
        "Bill Gates",
        "Jeff Bezos",
        "Elon Musk",
        "Mark Zuckerberg",
        "Hillary Clinton",
        "Donald Trump",
        "Joe Biden",
        "Vladimir Putin",
        "Xi Jinping",
        "Kim Jong-un",
        "The Pope",
        "The Dalai Lama",
        "The Queen of England",
        "The President of the United States",
        "The Prime Minister of Canada",
        "The Chancellor of Germany",
        "The President of France",
        "The Prime Minister of Japan",
        "The President of Russia",
        "The President of China",
        "The Leader of North Korea",
    };

    // Evidence
    char *evidence[] = {
        "The moon landing footage is fake.",
        "The 9/11 attacks were an inside job.",
        "The government has alien bodies in Area 51.",
        "Bigfoot footprints have been found.",
        "The Loch Ness Monster has been photographed.",
        "The Bilderberg Group has secret meetings to control the world.",
        "The Illuminati has infiltrated the highest levels of government.",
        "The CIA killed JFK.",
        "Paul McCartney's face is different on the cover of the Abbey Road album.",
        "Elvis Presley's grave is empty.",
        "Area 51 is a secret alien base.",
        "The Bermuda Triangle is a portal to another dimension.",
        "The Vatican has ancient alien artifacts.",
        "The Pyramids of Giza were built by extraterrestrials.",
        "The Great Wall of China was built to keep out aliens.",
        "The government is using mind control on the population.",
        "Chemtrails are real and they are used to poison the population.",
        "The Earth is flat.",
        "The sun is a hologram.",
        "The government is planning to implant microchips into everyone.",
        "The world is going to end in 2012.",
        "The world is going to end in 2020.",
        "The world is going to end in 2025.",
        "The world is going to end in 2030.",
        "The world is going to end in 2035.",
        "The world is going to end in 2040.",
        "The world is going to end in 2045.",
        "The world is going to end in 2050.",
        "The world is going to end in 2055.",
        "The world is going to end in 2060.",
        "The world is going to end in 2065.",
        "The world is going to end in 2070.",
        "The world is going to end in 2075.",
        "The world is going to end in 2080.",
        "The world is going to end in 2085.",
        "The world is going to end in 2090.",
        "The world is going to end in 2095.",
        "The world is going to end in 2100.",
    };

    // Generate a random conspiracy theory
    int theory_index = rand() % (sizeof(theories) / sizeof(char *));
    int suspect_index = rand() % (sizeof(suspects) / sizeof(char *));
    int evidence_index = rand() % (sizeof(evidence) / sizeof(char *));

    printf("**Conspiracy Theory:** %s\n", theories[theory_index]);
    printf("**Suspect:** %s\n", suspects[suspect_index]);
    printf("**Evidence:** %s\n", evidence[evidence_index]);

    return 0;
}