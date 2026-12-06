#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

int having_Leading_Suit (card player[CARDS_PER_PLAYER], int count, int leadingsuit); // Checking whether the player has the leading suit.

int valid_Card (card player[CARDS_PER_PLAYER], int count, int position, int leadingsuit); // Checking whether the selected card is valid.

int selecting_Human_Card (card player[CARDS_PER_PLAYER], int count, int leadingsuit); // Getting the card selection form the human
										      
int generating_Valid_Move (card player[CARDS_PER_PLAYER], int count, int leadingSuit); // Generating a valid move for the computer player

int select_Partner_Card (card player[CARDS_PER_PLAYER], int count, int leadingsuit,  int trumpsuit); // Getting teh card selection from the computer partner

int select_Opponent_Card (card player[CARDS_PER_PLAYER], int count, int leadingsuit, int trumpsuit); //Getting the card for the opponent 

void remove_Card (card player[CARDS_PER_PLAYER], int count, int position); // Removing the card after it has played


#endif

