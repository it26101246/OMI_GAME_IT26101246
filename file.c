#include <stdio.h>
#include "file.h"

// This file contains 04 functions 

// Saving the cards received by the computer patner into a text file //FUNCTION 01

void save_Partner_Cards(card player[CARDS_PER_PLAYER], int count)
{
    
    FILE *fp;
    int position;

    fp = fopen(PARTNER_FILE, "w"); // Opening the text file to save the partner's cards

    
    if(fp == NULL) // Confirm whether the file has opened 
    {
        
	printf("Unable to open the partner file.\n");
        return;
    
    }

    
    for(position = 0; position < count; position++)
    {
        
	fprintf(fp, "%d %d\n", player[position].suit, player[position].rank); // Writing the suit and rank of each card into the file
    
    }

    
    fclose(fp); // Closing file after saving all the cards

}


// Reading suit and rank of each card stored in the partner's text file  // FUNCTION 02


int read_Partner_Cards(card player[CARDS_PER_PLAYER])
{
    FILE *fp;
    int count = 0;

    fp = fopen(PARTNER_FILE, "r"); // Opening the partner's text file in reading mode

    
    if(fp == NULL) // Checking whether the file has opened successfully
    {
        
	printf("Unable to read the partner file.\n");
        return -1;
    
    }

    
    while(count < CARDS_PER_PLAYER) // Making sure the number of cards does not exceed eight
    {
        
	if(fscanf(fp, "%d %d", &player[count].suit, &player[count].rank) != 2) // Reading the suit and rank of each card
        {
            
	   break;
        
	}

        count++; // Increasing the count after reading a card successfully
    
    }

    
    fclose(fp); // Closing the file after reading the cards

    
    return count; // Returning the number of cards read from the file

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

