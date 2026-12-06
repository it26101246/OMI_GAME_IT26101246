#ifndef FILE_H
#define FILE_H

#include "card.h"

#define PARTNER_FILE "partner.txt" // Text file used to store the computer partner's cards
#define LOG_FILE "game_log.txt" // Text file used to record the activities of the game

void save_Partner_Cards(card player[CARDS_PER_PLAYER], int count); // Saving the cards received by the computer partner

int read_Partner_Cards(card player[CARDS_PER_PLAYER]); // Reading the cards of the computer partner from the text file

void update_Partner_Cards(card player[CARDS_PER_PLAYER], int count); // Updating the remaining cards after the partner plays a card

void log_Game_Activity(const char message[]); // Recording the activities that take place throughout the game

#endif
