#include "card.h"
#include "player.h"
#include "battle.h"
#include "player.h"

int rounds = 0;
bool p1First;
bool p2First;

int p1Choice; // use these to figure out if which we should attack scenario we should play
int p2Choice; // use these to figure out if which we should attack scenario we should play


void printBattleData()
{
  printf("%s current life points: %d \n" , player1.name, player1.hp);
  printf("%s current life points: %d \n \n" , player2.name, player2.hp);
  rounds++;
  
}

void printActivation(Player *player, Queue *q)
{
  if(!isEmpty(q))
  {
    MonsterCard card = q->cards[q->front];

    printf("%s activates %s atk %d def %d \n", player->name,card.name, card.atk, card.def);
  }
}

void coinFlip()
{
  srand(time(NULL));
  int p1num = 1;
  int p2num = 2;

  int randNum = (rand() % 2) + 1;

  if(randNum == 1)
  {
    printf("num was 1 player 1 goes first \n \n \n");
    p1First = true;
  }
  else if(randNum == 2)
  {
    printf("num was 2 player 2 goes first \n \n \n");
    p2First = true;
  }
}

void LPCalculations(int *currLP, int damage)
{
  *currLP -= damage;
  
}

// use this if we have one attcker and other is defensive
int getDamage1Atk(int atk, int def, Player *player)
{
  // need to check for type bonuses calcualtions
  int damage = atk - def;
  if(damage < 0)
  {
   damage = 0;
  }

   if(!isEmpty(&player1.atkQueue) && !isEmpty(&player2.defQueue))
   {
      printActivation(&player1, &player1.atkQueue);
      printActivation(&player2, &player2.defQueue);
      printf("%s attacks %s\n",
      player1.atkQueue.cards[player1.atkQueue.front].name,
      player2.defQueue.cards[player2.defQueue.front].name);
   }
   else if(!isEmpty(&player2.atkQueue) && !isEmpty(&player1.defQueue))
   {
      printActivation(&player1, &player1.defQueue);
      printActivation(&player2, &player2.atkQueue);
      printf("%s attacks %s\n",
      player2.atkQueue.cards[player2.atkQueue.front].name,
      player1.defQueue.cards[player1.defQueue.front].name);
   }

  printf("damage dealt: %d to %s \n", damage, player->name);
  LPCalculations(&player->hp,damage);
  printBattleData();
  return damage;
}

// use if we have 2 attackers
int getDamage2Atk(int atk1,int atk2)
{
  int damage = 0;

  if(p1First == true)
  {
    printActivation(&player1, &player1.atkQueue);
    printActivation(&player2, &player2.atkQueue);
    printf("%s attacks %s \n", player1.atkQueue.cards[player1.atkQueue.front].name,  player2.atkQueue.cards[player2.atkQueue.front].name);
  }
  else if(p2First == true)
  {
    printActivation(&player1, &player1.atkQueue);
    printActivation(&player2, &player2.atkQueue);
    printf("%s attacks %s \n", player2.atkQueue.cards[player2.atkQueue.front].name,  player1.atkQueue.cards[player1.atkQueue.front].name);
  }
  
  if(atk1 > atk2)
  {
    // need to check for type bonuses
    damage = atk1 - atk2;
    LPCalculations(&player2.hp,damage);
   
    printf("damage dealt to player 2: %d\n", damage);
    printBattleData();
    
    return damage;
  
  }
  else if(atk2 > atk1)
  {
    damage = atk2 - atk1;
    LPCalculations(&player1.hp,damage);

    printf("damage dealt to player 1: %d \n", damage);
    printBattleData();
    return damage;
  }
  else if(atk1 == atk2)
  {
    printf("%s attacks %s \n", player2.atkQueue.cards[player2.atkQueue.front].name,  player1.atkQueue.cards[player1.atkQueue.front].name);
    printf("Both cards have the same attack so no neither player talkes damage \n");
    printBattleData();
    return 0;
  }
}

void removeAtIndex(MonsterCard hand[5], Player *player, int index)
{
  for(int i = index; i < player->handCount - 1; i++) 
  {
    player->hand[i] = player->hand[i + 1];
  }
  player->handCount--;
  // if deck top is zero then we don't have cards to draw 
  if(player->deck.top > 0)
  {
    drawCard(player);
  }
  
}

void removeBattleCards(Queue *q)
{
  if(!isEmpty(q))
  {
    dequeue(q);
  }
}

void endBattle()
{
  if(player1.hp <= 0)
  {
    printf("player2 wins!\n");
  }
  else if(player2.hp <= 0 )
  {
    printf("player1 wins!\n");
  }
  else if(player1.deck.top == 0 && player2.deck.top == 0)
  {
    // draw condition occurs when both players run out of cards
    printf("draw! \n");
  }
  
  //printf("player1 life points %d", p1_hp);
  //printf("player2 life points %d", p2_hp);
  printf("rounds played: %d \n", rounds);
}

int displayTurnMenu(MonsterCard hand[5], Player *player)
{
  int choice = 0;

  while (choice != 1 && choice != 2)
  {
    printf("%s's turn \n \n",player->name);
    // print hand 
    for(int i = 0; i < player->handCount; i++)
    {
     printf("%s %d %d %s \n", player->hand[i].name, player->hand[i].atk, player->hand[i].def,  player->hand[i].type);
    }
    
    printf("choose a number (1-2) 1 to activate an attack card \n");
    printf("2 to activate a defense card \n");
    scanf("%d" , &choice);

    if(choice != 1 && choice != 2)
    {
      printf("invalid choice");
    }
    printf("\n");

  }
  
  if(choice == 1)
  {
    int atkChoice = 0;
    while(atkChoice < 1 || atkChoice > player->handCount)
    {
      printf("choose an attack card to activate (1-%d)\n",  player->handCount);
      printf("player hand: %d \n", player->handCount);

     // display list of cards in hand
     for(int i = 0; i < player->handCount; i++)
     {
      printf("%s %d %d %s \n", player->hand[i].name, player->hand[i].atk, player->hand[i].def,  player->hand[i].type);
     }
     printf("\n");

      if(scanf("%d", &atkChoice) != 1)
      {
        int c;

        while((c = getchar()) != '\n' && c != EOF);

        if(c == EOF)
          return 0;

        atkChoice = 0;
      }
      
     if(atkChoice < 0 || atkChoice > player->handCount)
     {
       printf("invalid selection try again\n");
       printf("%s's turn \n \n",player->name);
     }
  
    
    }
     atkChoice--;
     enqueue(&player->atkQueue, player->hand[atkChoice]);
     removeAtIndex(player->hand, player, atkChoice);

     return choice;
   
  }
  else if(choice == 2)
  {
    // display list of cards in hand
    int defChoice = 0;

    while(defChoice < 1 || defChoice > player->handCount)
    {
      printf("choose a defense card to activate (1-%d)\n",  player->handCount);
      printf("player hand: %d \n", player->handCount);

      for(int i = 0; i < player->handCount; i++)
      {
       printf("%s %d %d %s \n", player->hand[i].name, player->hand[i].atk, player->hand[i].def, player->hand[i].type);
      }
      
      if(scanf("%d", &defChoice) != 1)
      {
        int c;

        while((c = getchar()) != '\n' && c != EOF);

        if(c == EOF)
          return 0;

        defChoice = 0;
      }
      
      if(defChoice < 0 || defChoice > player->handCount)
      {
       printf("invalid selection try again\n");
       printf("%s's turn \n \n",player->name);
      }
    }
    
    defChoice--;
    enqueue(&player->defQueue, player->hand[defChoice]);
    removeAtIndex(player->hand, player, defChoice);
    return choice;
    
  }
  else
  {
    printf("invalid choice \n \n");
  }
}



