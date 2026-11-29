#ifndef BATTLE_H
#define BATTLE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>
#include "player.h"

void declareWinner(void);

bool coinFlip(void);

void handleBattle(MonsterCard card1, MonsterCard card2);

void LPCalculations(int *currLP, int damage);

int getDamage1Atk(int atk, int def, Player *player, Player *player1, Player *player2, int *rounds);

int getDamage2Atk(int atk1, int atk2, Player *player1, Player *player2, bool p1First, int *rounds);

void endBattle(Player *player1, Player *player2, int rounds);

int displayTurnMenu(MonsterCard hand[5], Player *player);

void removeAtIndex(MonsterCard hand[5], Player *player, int index);

void removeBattleCards(Queue *q);

void printBattleData(Player *player1, Player *player2, int *rounds);

void printActivation(Player *player, Queue *q);

#endif
