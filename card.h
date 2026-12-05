#ifndef CARD_H
#define CARD_H

// The following shows the symbolic constants being in the game

#define CARDS_IN_DECK 32
#define NO_OF_SUITS 4
#define NO_OF_PLAYERS 4
#define CARDS_PER_PLAYER 8

// The following shows the data type which is been used for the upcoming functions

typedef struct 
{
	int suit;
	int rank;
}card;


// Declarying the function prototypes in order to get the 8 cards to each of the player

void initializeDeck (card cards[CARDS_IN_DECK]); // Initializing the cards in an array
void shuffleCards (card cards[CARDS_IN_DECK]);   // Shuffling the cards in that array itself
void distributingCards (card cards[CARDS_IN_DECK], card disribution[NO_OF_PLAYERS][CARDS_PER_PLAYER], int phase);  // Distributing the cards to each player, where the disribution will give 8 cards to each player
void displayCards (card display[CARDS_PER_PLAYER], int count);  // Display what are the 8 cards that each player has in his hand



#endif 
