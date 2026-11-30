#include <stdio.h>
#include <stdlib.h>
#include "card.h" // Including the card header file


void initializeDeck (card cards[CARDS_IN_DECK])
{
	int suit, rank, index = 0;

	for (suit=0; suit<NO_OF_SUITS; suit++) // looping through the 4 suits
	{
		for (rank=7; rank<15; rank++); // going into one suit and looping the eight ranks
		{
			cards[index].suit = suit; //assigining values for each array
			cards[index].rank = rank; //assigining value for each array

			index++; // increment of index
		}

	}

}

void shuffleCards (card cards[CARDS_IN_DECK])
{
	for 



       	
