#include <stdio.h>
#include <string.h>
#include "file.h"

// This file contains 04 functions 

// Saving the cards received by the computer patner into a text file //FUNCTION 01


void save_Partner_Cards(card player[CARDS_PER_PLAYER], int count)
{
    FILE *fp;
    int position;

    char suitNames[NO_OF_SUITS][10] = {"Clubs", "Diamonds", "Hearts", "Spades"};

    char rankNames[8][6] = {"7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

    fp = fopen(PARTNER_FILE, "w"); // Opening the partner's file in writing mode

    
    if(fp == NULL)
    {
        
	printf("Unable to open the partner file.\n");
        return;
    
    }

    
    fprintf(fp, "%d\n", count); // Writing the number of remaining cards

    
    for(position = 0; position < count; position++)
    {
        
	 fprintf(fp, "%s of %s\n", rankNames[player[position].rank - 7], suitNames[player[position].suit]); // Writing the name of each card
    
    }

    
    fclose(fp); // Closing the partner's file

}



// Reading suit and rank of each card stored in the partner's text file  // FUNCTION 02

int read_Partner_Cards(card player[CARDS_PER_PLAYER])
{
    FILE *fp;

    int count, position, i;

    char rank[6];
    char suit[10];

    char suitNames[NO_OF_SUITS][10] = {"Clubs", "Diamonds", "Hearts", "Spades"};

    char rankNames[8][6] = {"7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

    fp = fopen(PARTNER_FILE, "r"); // Opening the partner's file in reading mode

    
    if(fp == NULL)
    {
        
	printf("Unable to read the partner file.\n");
        return -1;
    
    }

    
    if(fscanf(fp, "%d", &count) != 1 || count < 0 || count > CARDS_PER_PLAYER)
    {
        
	fclose(fp);
        return -1;
    
    }

    
    for(position = 0; position < count; position++)
    {
        
	if(fscanf(fp, "%5s of %9s", rank, suit) != 2)
        {
            
            fclose(fp);
            return -1;
        
	}

        player[position].rank = -1;
        player[position].suit = -1;

        
	for(i = 0; i < 8; i++)
        {
            
            if(strcmp(rank, rankNames[i]) == 0)
            {
                
		player[position].rank = i + 7; // Converting the rank name into its numerical value
                break;
            
	    }
        
	}

        
	for(i = 0; i < NO_OF_SUITS; i++)
        {
            
	    if(strcmp(suit, suitNames[i]) == 0)
            {
                player[position].suit = i; // Converting the suit name into its numerical value
                break;
            
	    }
        }

        
	if(player[position].rank == -1 || player[position].suit == -1)
        {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp); // Closing the partner's file

    return count; // Returning the number of remaining cards

}



// Updating the patner's text file with the remaining cards after plying a speacific card  //FUNCTION 03


void update_Partner_Cards(card player[CARDS_PER_PLAYER], int count)
{
    
      save_Partner_Cards(player, count);  // Saving the remaining cards by replacing the previous contents of the file

}



// Recording the activities that take place throughout the game in a log file  //FUNCTION 04


void log_Game_Activity(const char message[])
{
    FILE *fp;

    fp = fopen(LOG_FILE, "a"); // Opening the log file to add new game activities

    
    
    if(fp == NULL) // Checking whether the log file has opened successfully
    {
        
	printf("Unable to open the game log file.\n");
        return;
    
    }

    
    fprintf(fp, "%s\n", message); // Writing the received game activity into the log file

    fclose(fp); // Closing the log file after recording the activity
}

