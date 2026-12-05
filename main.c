#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"

int main ()
{
	card cards [CARDS_IN_DECK]; // Declaring the card deck
	card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER]; // Declaring the the shuffled 8 cards of each player

	srand(time(NULL));

	initializeDeck(cards);
	shuffleCards(cards);

	distributingCards(cards, distribution, 1); // Distributing cards before trump selection
        displayCards(distribution[0], 4); // Display cards before the trump selection

	distributingCards(cards, distribution, 2); // Distributing cards after trump selection
	displayCards(distribution[0], 8); // Dislay cards after trump selection

	return 0;

}
