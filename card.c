#include <stdio.h>
#include <stdlib.h>
#include "card.h" 


void initializeDeck (card cards[CARDS_IN_DECK])
{
	int suit, rank, index = 0;

	for (suit=0; suit<NO_OF_SUITS; suit++) // looping through the 4 suits
	{
		for (rank=7; rank<15; rank++) // going into one suit and looping the eight ranks
		{
			cards[index].suit = suit; //assigining values for each array
			cards[index].rank = rank; //assigining value for each array

			index++; // increment of index
		}

	}

}


// Suffling all the cards in random from the cards array

void shuffleCards (card cards[CARDS_IN_DECK])
{
	int i;
	int j;
	card temp;

// looping the cards, where the variable temp will be a free space in order to store the card which is about to get swap

	for (i= CARDS_IN_DECK - 1; i > 0; i = i -1)	// Starting the loop from the last element of the array which is [31]
	{
		j = rand() % (i+1);        // Generates a random number and with the modulas it find the remainder and for that speacific value it allocated a space in the array
		
		// Swapping the cards in between the variable temp,i and j
		
		temp = cards[i];
		cards[i] = cards[j];
		cards[j] = temp;

	}

}


// Using the the shuffled cards array assigning cards to the 2D array created for the 4 players along with the 8 cards which they have

void distributingCards (card cards[CARDS_IN_DECK], card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER], int phase)
{
	int player, position; // player - To which player does that speacific card will be assigned, position - at which position in their hand will the card will be given. 
	int index, start;    // index - From which position does the card is drawn from the suffled deck,  Start - From which position in players hand do we start filling the card.

	if (phase == 1) // here phase refers the 2 stages, 1st phase is before trump selection and the 2nd phase is after the trump selection. 
	{
		index = 0;
		start = 0;

	}

	else if (phase == 2)
	{
		index = 16;
		start = 4;

	}

	else
	{
		return;
	
	}

	
	for (player = 0; player < NO_OF_PLAYERS; player++) // Provided the card to each player during the two phases mentioned above
	{

		for (position = start; position < start + 4; position++) // start ensures that in which stage does ditribution is happening, before and after trump selection
		{
			distribution[player][position] = cards[index];

	        	index++; 

		}
	
	}

}

// Displaying the cards used by the player (In person)
void displayCards (card display[CARDS_PER_PLAYER], int count) // count - No of cards being displayed
{
	int position; 

	printf("\nYour Cards:\n");

	for (position = 0; position < count; position++) // Displaying the cards with the relavent names in a usual card deck
	{
		printf("%d. ", position + 1); // Displaying card number in order


		switch (display[position].rank) // Defining names of the card based on its rank
		{
                     case 11:
			printf("Jack");
			break;

		     case 12:
			printf("Queen");
                        break;

		     case 13:
			printf("King");
			break;
		       
		     case 14:
			printf("Ace");
			break;

		     default:
			printf("%d", display[position].rank);

		}


		printf(" of ");

		switch(display[position].suit) // Assigning names of the suits
		{

			case 0:
			    printf("Clubs");
			    break;

			case 1:
			    printf("Diamonds");
                            break;

			case 2:
			    printf("Hearts");
			    break;

			case 3:
			    printf("Spades");
			    break;

	        }

		printf("\n");



	}


}



   




				








	



      
