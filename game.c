#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "file.h"

// The game file has 07 functions

// Selecting the trump card // FUNCTION 01

int selecting_Trump(card player[CARDS_PER_PLAYER], int trumpPlayer)
{
    int trumpsuit;
    int position;
    int character; // CLears out invalid character entered
    int suitCount[NO_OF_SUITS] = {0}; // suitCount - stores the number of cards belonging to each suit

    if (trumpPlayer == 0) // Checking whether the human player selects the trump
    {
        displayCards(player, 4); // Displaying the first four cards

        printf("\nSelect the trump suit\n");
        printf("1. Clubs\n");
        printf("2. Diamonds\n");
        printf("3. Hearts\n");
        printf("4. Spades\n");

        while (1)
        {
            printf("Enter your choice: ");

            if (scanf("%d", &trumpsuit) == 1 && trumpsuit >= 1 && trumpsuit <= 4)   // Checking the entered suit number
            {
               
		    return trumpsuit - 1;  // Converting the choice into the suit value
            }


            while ((character = getchar()) != '\n')  // Clearing the invalid input
            {
                
		if (character == EOF)
                {
                    
		    return -1;
                }

	    }

            printf("Invalid choice. Try again.\n");
        }

    }

    
    else   // Selecting the trump for a computer player
    {
        
	for (position = 0; position < 4; position++)          // Going through the first four cards
        {
            
	    suitCount[player[position].suit]++;   // Counting the cards in each suit
        
	}

        
	trumpsuit = player[0].suit;      // Taking the first card's suit initially

        
	for (position = 0; position < NO_OF_SUITS; position++)
        {
            
	    if (suitCount[position] > suitCount[trumpsuit]) // Finding the suit with the most cards
            {
                
		 trumpsuit = position;
	    
	    }

        }

        return trumpsuit; // Returning the selected trump suit
    
    }

}



// Determining the trick winner // FUNCTION 02

int determining_Trick_Winner(card playedCards[NO_OF_PLAYERS], int leadingsuit, int trumpsuit)
{
    int position;
    int winner = 0; // Taking the first played card as the initial winner

    
    for (position = 1; position < NO_OF_PLAYERS; position++) // Checking the other three cards
    {
        
	if (playedCards[position].suit == trumpsuit) // Checking whether the card is a trump
        {
            
            if (playedCards[winner].suit != trumpsuit) // Trump wins against a non-trump card
            {
                winner = position;
            
	    }


            else if (playedCards[position].rank > playedCards[winner].rank) // Comparing the trump card ranks
            {
                winner = position;
            
	    }
        
	}

        else if (playedCards[position].suit == leadingsuit && playedCards[winner].suit != trumpsuit) // Checking the leading suit when the winning card is not a trump
        {
            
	    if (playedCards[position].rank > playedCards[winner].rank) // Comparing the ranks
            {
                winner = position;
            
	    }
        
	}
    
    }

    return winner; // Returning the position of the winning card

}


// Playing one complete trick, where four players will be placing one card baed on the suit  //FUNCTION 03


int play_Trick(card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER], int count[NO_OF_PLAYERS], int leader, int trumpsuit)
{
    card playedCards[NO_OF_PLAYERS];

    int turn, player, position, winner;
    int leadingsuit = -1;
    int partnerCount; // Storing the number of cards read from the partner's file

    char message[100]; // Storing the messages to be recorded in the log file

    char suitNames[NO_OF_SUITS][10] = {"Clubs", "Diamonds", "Hearts", "Spades"};

    char rankNames[8][6] = {"7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

    printf("\nTrump Suit: %s\n", suitNames[trumpsuit]); // Displaying the selected trump suit

    
    for(turn = 0; turn < NO_OF_PLAYERS; turn++)
    {
        
	player = (leader + turn) % NO_OF_PLAYERS; // Finding the player whose turn it is

        printf("\nPlayer %d's turn\n", player + 1);

        
	if(leadingsuit != -1)
        {
            
	   printf("Leading Suit: %s\n", suitNames[leadingsuit]); // Displaying the leading suit
        }

        
	if(player == 0) // Human player selecting a card
        {
            
	   position = selecting_Human_Card(distribution[player], count[player], leadingsuit);
        }
        
	else if(player == 2) // Computer partner selecting a card
        {
            
	    partnerCount = read_Partner_Cards(distribution[player]); // Reading the remaining cards from the partner's file

            
	    if(partnerCount != count[player])
            {
                
		printf("Error reading partner's cards.\n");
                return -1;
            }

            
	    position = select_Partner_Card(distribution[player], count[player], leadingsuit, trumpsuit);
        
	}
        
	else // Computer opponent selecting a card
        {
            
	    position = select_Opponent_Card(distribution[player], count[player], leadingsuit, trumpsuit);
        
	}

        
	if(position < 0 || position >= count[player])
        {
            
	    return -1; // Stopping the trick if the selected card position is invalid
        }


        
	playedCards[turn] = distribution[player][position]; // Storing the card played by the player

        
	if(turn == 0)
        {
            
	   leadingsuit = playedCards[turn].suit; // Taking the suit of the first card as the leading suit
        
	}

        
	
	
	printf("Player %d played %s of %s\n", player + 1,
               rankNames[playedCards[turn].rank - 7],
               suitNames[playedCards[turn].suit]); // Displaying the card played by the player

        
	
	sprintf(message, "Player %d played %s of %s", player + 1,
                rankNames[playedCards[turn].rank - 7],
                suitNames[playedCards[turn].suit]); // Preparing the details of the played card

        
	
	log_Game_Activity(message); // Recording the played card in the log file

        
	
	remove_Card(distribution[player], count[player], position); // Removing the played card

        
	
	count[player]--; // Reducing the number of remaining cards

        
	
	if(player == 2)
        {
            
	   update_Partner_Cards(distribution[player], count[player]); // Updating the partner's remaining cards in the text file
        
	}
    
    
    }

    
    
    
    winner = determining_Trick_Winner(playedCards, leadingsuit, trumpsuit);

    
    winner = (leader + winner) % NO_OF_PLAYERS; // Finding the actual player who won the trick

    
    printf("\nPlayer %d won the trick.\n", winner + 1);

    
    
    sprintf(message, "Player %d won the trick.", winner + 1); // Preparing the details of the trick winner

    
    log_Game_Activity(message); // Recording the trick winner in the log file

    
    return winner; // Returning the player who will lead the next trick

}


// Counting the tricks won by each team and determining the wining team in the game // FUNCTION 04


int play_Deal(card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER], int leader, int trumpsuit)
{
    int trick, winner, player;
    int team1Tricks = 0;
    int team2Tricks = 0;
    int count[NO_OF_PLAYERS];

    
    for(player = 0; player < NO_OF_PLAYERS; player++)
    {
        count[player] = CARDS_PER_PLAYER; // Setting the initial card count for each player
    }

    
    for(trick = 0; trick < TRICKS_PER_DEAL; trick++)
    {
        printf("\nTrick %d\n", trick + 1);

        winner = play_Trick(distribution, count, leader, trumpsuit); // Playing a single trick

        
	if(winner == -1)
        {
            return -1; // Stopping if the trick could not be completed
        
	}

        
	if(winner == 0 || winner == 2) // Checking whether Team 1 won
        {
            team1Tricks++;
        
	}
        
	else // Team 2 won the trick
        {
            team2Tricks++;
        
	}

        leader = winner; // The winning player leads the next trick
    
    }

    
    printf("\nTeam 1 won %d tricks\n", team1Tricks);
    printf("Team 2 won %d tricks\n", team2Tricks);

    
    return determining_The_Deal_Winner(team1Tricks, team2Tricks); // Finding the winning team

}



// Determining the wining team based on the no of tricks won by the the speacific team.  // FUNCTION 05


int determining_The_Deal_Winner(int team1Tricks, int team2Tricks)
{
    
    if(team1Tricks > team2Tricks) // Checking whether Team 1 has won more tricks than Team 2
    {
        
	printf("\nTeam 1 won the deal.\n");
        return 0; 
    
    }
    
    else if(team2Tricks > team1Tricks) // Checking whether Team 2 has won more tricks than Team 1
    {
        
	printf("\nTeam 2 won the deal.\n");
        return 1; 
    
    }
    
    else // Both teams have won an equal number of tricks
    {
        
	printf("\nThe deal ended in a draw.\n");
        return 2; 
    
    }

}


// Updating the points of the wining team based on trump selction and score level // FUNCTION 06

void updating_The_Score(int scores[NO_OF_TEAMS], int winningTeam, int trumpPlayer, int *specialDeal)
{
    int trumpTeam;

    
    if(winningTeam < 0 || winningTeam >= NO_OF_TEAMS)
    {
        
	if(winningTeam == 2) // Checking whether the deal ended in a draw
        {
            *specialDeal = 1; // Applying special scoring to the next deal
            printf("\nThe next deal will be a special scoring deal.\n");
        
	}
        
	return;
    }

    
    trumpTeam = trumpPlayer % 2; // Finding the team that selected the trump suit

    
    if(*specialDeal == 1) // Checking whether this is a special scoring deal
    {
        scores[winningTeam] += 2; // Giving two points to the winning team
        *specialDeal = 0; // Returning to the normal scoring system
    }
    
    
    else if(winningTeam == trumpTeam) // Checking whether the team that selected the trump won
    {
        scores[winningTeam] += 1; // Adding one point to the winning team's score
    
    }
    
    
    else // The team that selected the trump has lost the deal
    {
        
	scores[winningTeam] += 2; // Adding two points to the opposing team's score
    
    }

    
    printf("\nTeam 1 Score: %d\n", scores[0]);
    printf("Team 2 Score: %d\n", scores[1]);


}



// Checking whether the team has scored 10 points and deciding the wining team  //FUNCTION 07

int check_The_Match_Winner(int scores[NO_OF_TEAMS])
{
    
    if(scores[0] >= WINNING_SCORE) // Checking whether Team 1 has reached the required score
    {
        
	printf("\nTeam 1 won the match.\n");
        return 0; 
    }
    
    
    else if(scores[1] >= WINNING_SCORE) // Checking whether Team 2 has reached the required score
    {
        
	printf("\nTeam 2 won the match.\n");
        return 1; 
    }

    
    return -1; // Neither team has reached the required score


}
