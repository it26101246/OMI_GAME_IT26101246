#include <stdio.h>
#include <stdlib.h>
#include "player.h"

// The player.h contains 7 functions

//Confirming whther the player has the leading suit     // FUNCTION 01

int having_Leading_Suit (card player[CARDS_PER_PLAYER], int count, int leadingsuit)
{
	int position;

	for (position = 0; position < count; position++) // Cross checks with the players that whther do the have same suit same as the leading suit
	{
		if (player[position].suit == leadingsuit)
		{
			return 1;

		}

	}

	return 0;

}

// Confirming whther the selected card is valid // FUNCTION 02

int valid_Card (card player [CARDS_PER_PLAYER], int count, int position, int leadingsuit)
{
	if (position < 0 || position >= count) // Cheking the selected card position
	{
		return 0;

	}

	if (leadingsuit == -1) // allowing player to select any card in order to start with the leading suit
	{
	       return 1;

        }


        if (having_Leading_Suit(player, count, leadingsuit) == 1) // confirming whther the player has the leading suit in his card set
	{

		if (player[position].suit == leadingsuit)
		{
			return 1;
		}

		return 0;

	}

	return 1;

}

// Getting the card selection form the human player //FUNCTION 03

int selecting_Human_Card (card player[CARDS_PER_PLAYER], int count, int leadingsuit)
{
	int position;
	int character;

	displayCards(player, count); // Displaying the last  4 remaining cards of human player


	while (1)
	{
		printf("Select a card: ");

		if (scanf("%d", &position) != 1) //confirming whthere the entered value is an integer
		{
			while((character = getchar()) != '\n') //avoiding invalid input, if else programming will be running continuosly without stoping.
			{
				if (character == EOF) // checking whther the input has ended
				{
					return -1;

				}

			}

		printf("Please enter a valid number.\n");
		continue;

	        }


		if (position < 1 || position > count) // checking whther the enteed number is available
		{
			printf("Invalid card number.\n");
			continue;

		}


		position = position - 1;

		if (valid_Card(player, count, position, leadingsuit) == 1) // confirming whther the selected card follow the game rules
		{
			return position;

		}

		printf("You must follow the leading suit.\n");

	}

}



// Generating a valid move for the computer player // FUNCTION 04

int generating_Valid_Move(card player[CARDS_PER_PLAYER], int count, int leadingsuit)
{
	int validCards[CARDS_PER_PLAYER];
	int validCount = 0;
	int position;


	for (position = 0; position < count; position++) //checking all the remainig cards of the computer player
        {

		if (valid_Card(player, count, position, leadingsuit) == 1) // cheking wthter thecard follow the game rules
		{
			validCards[validCount] = position;
			validCount++;
		}

	}

	if (validCount == 0) // Confirming whther there any valid cards
	{
		return -1;

	}


	position = rand() % validCount; // using rand() randomly selecting a card position
        
	return validCards[position];

}


   
// Getting the card selection from the computer partner // FUNCTION 05

int select_Partner_Card(card player[CARDS_PER_PLAYER], int count, int leadingsuit, int trumpsuit)
{
    int position;
    int selected;

                                                                     
    selected = generating_Valid_Move(player, count, leadingsuit); // Getting an initial valid card

    
    if (selected == -1) // Checking whether a valid card is available
    {
        return -1;
     }

    
    for (position = 0; position < count; position++) // Considering all the remaining cards
    {
        
       if (valid_Card(player, count, position, leadingsuit) == 1) // cheking whther the current card is valid
        {
            
            if (player[position].suit == trumpsuit && player[selected].suit != trumpsuit) // Giving priority to trump cards
            {
               
		   selected = position;
            }


	    else if ((player[position].suit == trumpsuit) == (player[selected].suit == trumpsuit)) // checking whther both cards have equal trump priority
            {
                
                if (player[position].rank > player[selected].rank) // giving priority to higher - ranking card
                
		{
                    selected = position;
                
		}
            
	    }
        
	}
    
    }

    
    return selected; //returns card position

}



// Selecting a card for the computer opponent //FUNCTION 06

int select_Opponent_Card(card player[CARDS_PER_PLAYER], int count, int leadingsuit, int trumpsuit)
{
    int position;
    int selected;

    selected = generating_Valid_Move(player, count, leadingsuit); // Getting a valid card first

    if (selected == -1) // Checking whether a valid card is available
    {
        return -1;
    
    }

    
    for (position = 0; position < count; position++) // Checking the remaining cards
    {
        
	if (valid_Card(player, count, position, leadingsuit) == 1) // Checking whether the card can be played
        {
            
	    if (player[selected].suit == trumpsuit && player[position].suit != trumpsuit) // Saving trump cards for later tricks
            {
                selected = position;
            
	    }

            else if ((player[position].suit == trumpsuit) == (player[selected].suit == trumpsuit)) // Checking if both cards are trumps or both are not trump cards
            {
                
		if (player[position].rank < player[selected].rank) // Choosing the card with the lower rank
                {
                    
		    selected = position;
                }

            }

        
	}
    }

    return selected; // Returning the position of the selected card

}


// Removing the card after it has been played //FUNCTION 07

void remove_Card (card player[CARDS_PER_PLAYER], int count, int position)
{
	int i;

	if (position < 0 || position >= count) // Checking whther the card position is valid
        {
		return;
	
	}

	for (i = position; i < count - 1; i++) // Going through he cards after the selected card
	{
		player[i] = player[i + 1]; //Moving each remaining card into one position forwad

	}

}


	

		
	




