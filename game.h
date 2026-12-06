#ifndef GAME_H
#define GAME_H

#include "card.h"
#include "player.h"

#define TRICKS_PER_DEAL 8  
#define WINNING_SCORE 10   
#define NO_OF_TEAMS 2     

int selecting_Trump(card player[CARDS_PER_PLAYER], int trumpPlayer);   // Selecting the trump suit

int determining_Trick_Winner(card playedCards[NO_OF_PLAYERS], int leadingsuit, int trumpsuit);   // Finding who won the trick

int play_Trick(card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER], int count[NO_OF_PLAYERS], int leader, int trumpsuit);  // Playing a single trick

int play_Deal(card distribution[NO_OF_PLAYERS][CARDS_PER_PLAYER], int leader, int trumpsuit);  // Playing all eight tricks in a deal

int determining_The_Deal_Winner(int team1Tricks, int team2Tricks);  // Finding which team won the deal

void updating_The_Score(int scores[NO_OF_TEAMS], int winningTeam, int trumpPlayer, int *specialDeal);  // Updating the scores of the teams

int check_The_Match_Winner(int scores[NO_OF_TEAMS]);  // Checking whether a team has won the match

#endif 
