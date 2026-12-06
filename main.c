#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"
#include "player.h"
#include "game.h"
#include "file.h"

int main()
{
    card cards[CARDS_IN_DECK]; // Declaring the card deck
    
    card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER]; // Storing the cards of each player

    int scores[NO_OF_TEAMS] = {0}; // Setting the initial scores of both teams to zero
    int trumpPlayer = 0; // Human player selects the trump in the first deal
    int trumpsuit;
    int winningTeam;
    int matchWinner = -1;
    int specialDeal = 0;
    int deal = 1;

    char message[100]; // Storing the messages to be recorded in the log file

    srand(time(NULL));

    printf("\nWelcome to the OMI Game\n");

    log_Game_Activity("A new OMI game has started.");

    
    while(matchWinner == -1) // Continuing the game until a team wins the match
    {
        
	printf("\nDeal %d\n", deal);

        
	initializeDeck(cards); // Initializing the 32 cards
        shuffleCards(cards); // Shuffling the initialized cards

        
	distributingCards(cards, distribution, 1); // Distributing the first four cards

        
	printf("\nPlayer %d will select the trump suit.\n", trumpPlayer + 1);

        
	trumpsuit = selecting_Trump(distribution[trumpPlayer], trumpPlayer); // Selecting the trump suit

        
	
	if(trumpsuit == -1)
        {
            
		
	   return 1;
        
	}

        
	sprintf(message, "Player %d selected trump suit %d.", trumpPlayer + 1, trumpsuit);
        log_Game_Activity(message);

        
	distributingCards(cards, distribution, 2); // Distributing the remaining four cards

        
	save_Partner_Cards(distribution[2], CARDS_PER_PLAYER); // Saving the computer partner's cards

        
	winningTeam = play_Deal(distribution, trumpPlayer, trumpsuit); // Playing the eight tricks of the deal

        
	if(winningTeam == -1)
        {
            
	    printf("\nThe deal could not be completed.\n");
            return 1;
        
	}

        
	updating_The_Score(scores, winningTeam, trumpPlayer, &specialDeal); // Updating the scores of both teams

        
	if(winningTeam == 2)
        {
            
	    log_Game_Activity("The deal ended in a draw.");
        
	}
        
	else
        {
            
	    sprintf(message, "Team %d won the deal.", winningTeam + 1);
            log_Game_Activity(message);
        
	}

        
	sprintf(message, "Team 1 Score: %d, Team 2 Score: %d", scores[0], scores[1]);
        log_Game_Activity(message);

        
	matchWinner = check_The_Match_Winner(scores); // Checking whether a team has won the match

        
	trumpPlayer = (trumpPlayer + 1) % NO_OF_PLAYERS; // Passing the trump selection to the next player

        
	deal++; // Moving to the next deal
    }

    
    sprintf(message, "Team %d won the match.", matchWinner + 1);
    log_Game_Activity(message);

    
    printf("\nThank you for playing OMI.\n");

    
    return 0;

}
