#include "battle.h"
#include "card.h"
#include "player.h"
#include <time.h>
#include <stdbool.h>

void createMenu()
{
    printf("========== YU-GI-OH! CARD BATTLE ==========\n");
    printf("1. Create Players \n");
    printf("2. Add Cards to Players \n");
    printf("3. Battle Other Player \n");
    printf("4. Quit Game\n");
}

int getUserInput()
{
    int userChoice = -1;
    printf("select an option: ");
    if(scanf(" %d", &userChoice) != 1)
    {
      int c; while((c = getchar()) != '\n' && c != EOF) {}
      return -1;
    }
    return userChoice;
}


void handleInput(int userChoice, Player *player1, Player *player2, MonsterCard cardArr[60], bool *playersHaveCardsState, bool *playersCreatedState, bool *battleStartedState, bool *battleEndedState) {
  
  bool playersHaveCards = *playersHaveCardsState;
  bool playersCreated = *playersCreatedState;
  bool battleStarted = *battleStartedState;
  bool battleEnded = *battleEndedState;
  bool p1First = false;

  int rounds = 0;

  switch(userChoice) {
    case 1:
      printf("players have been created \n \n");
      createPlayers(player1, player2);
      playersCreated = true; 
    break;

    case 2:
     
      if(playersCreated == true) {

        populateDeck(&player1->deck, cardArr);
        populateDeck(&player2->deck, cardArr);

        playersHaveCards = true;

        printf("cards have been added to players \n \n");
      } else {
        printf("create players before adding cards \n");
      }
      break;

    case 3:

      if(playersHaveCards == true && playersCreated == true) {
        battleStarted = true;
        printf("battling players \n \n");
        p1First = coinFlip();

        // draw cards
        queueHand(player1);
        queueHand(player2);
       
        // activate cards
        if(p1First == true) {
          while(battleEnded == false) {
            int p1Num = displayTurnMenu(player1->hand, player1);
            int p2Num = displayTurnMenu(player2->hand, player2);
      
            if(p1Num == 0 || p2Num == 0) {
              battleEnded = true;
              break;
            }
          
          if(p1Num == 1 && p2Num == 1) {
            player1->atkQueue.cards[player1->atkQueue.front].atk = atkBonus(player1->atkQueue.cards[player1->atkQueue.front].type, 
            player2->atkQueue.cards[player2->atkQueue.front].type, player1->atkQueue.cards[player1->atkQueue.front]);

            player2->atkQueue.cards[player2->atkQueue.front].atk = atkBonus(player2->atkQueue.cards[player2->atkQueue.front].type, 
            player1->atkQueue.cards[player1->atkQueue.front].type, player2->atkQueue.cards[player2->atkQueue.front]);

            getDamage2Atk(player1->atkQueue.cards[player1->atkQueue.front].atk, player2->atkQueue.cards[player2->atkQueue.front].atk, player1, player2, p1First, &rounds);
          } else if(p1Num == 1 && p2Num == 2) {
             player1->atkQueue.cards[player1->atkQueue.front].atk = atkBonus(player1->atkQueue.cards[player1->atkQueue.front].type, 
             player2->defQueue.cards[player2->defQueue.front].type, player1->atkQueue.cards[player1->atkQueue.front]);

             player2->defQueue.cards[player2->defQueue.front].def = defBonus(player1->atkQueue.cards[player1->atkQueue.front].type, 
             player2->defQueue.cards[player2->defQueue.front].type, player2->defQueue.cards[player2->defQueue.front]);
            
             getDamage1Atk(player1->atkQueue.cards[player1->atkQueue.front].atk, player2->defQueue.cards[player2->defQueue.front].def, player2, player1, player2, &rounds);
          } else if(p1Num == 2 && p2Num == 1) {

            player1->defQueue.cards[player1->defQueue.front].def = defBonus(player2->atkQueue.cards[player2->atkQueue.front].type,
            player1->defQueue.cards[player1->defQueue.front].type, player1->defQueue.cards[player1->defQueue.front]);

            player2->atkQueue.cards[player2->atkQueue.front].atk = atkBonus(player2->atkQueue.cards[player2->atkQueue.front].type, 
            player1->defQueue.cards[player1->defQueue.front].type, player2->atkQueue.cards[player2->atkQueue.front]);

            getDamage1Atk(player2->atkQueue.cards[player2->atkQueue.front].atk, player1->defQueue.cards[player1->defQueue.front].def, player1, player1, player2, &rounds);
          } else if(p1Num == 2 && p2Num == 2) {

            printf("player1 activates %s \n", player1->defQueue.cards[player1->defQueue.front].name);
            printf("player2 activates %s \n", player2->defQueue.cards[player2->defQueue.front].name);

            printf("%s and %s are defending so no battle takes place \n", player1->name, player2->name);
            printBattleData(player1, player2, &rounds);
          }
         
          removeBattleCards(&player1->atkQueue);
          removeBattleCards(&player1->defQueue);
          removeBattleCards(&player2->atkQueue);
          removeBattleCards(&player2->defQueue);
        
          if(player1->hp <= 0 || player2->hp <= 0 || player1->handCount <= 0 || player2->handCount <= 0)
          battleEnded = true;
        }


        endBattle(player1, player2, rounds);
      } else {
        while(battleEnded == false) {

          int p2Num = displayTurnMenu(player2->hand, player2);
          int p1Num = displayTurnMenu(player1->hand, player1);

          if(p1Num == 0 || p2Num == 0) {
            battleEnded = true;
            break;
          }
         
          if(p1Num == 1 && p2Num == 1) {
            player1->atkQueue.cards[player1->atkQueue.front].atk = atkBonus(player1->atkQueue.cards[player1->atkQueue.front].type, 
            player2->atkQueue.cards[player2->atkQueue.front].type, player1->atkQueue.cards[player1->atkQueue.front]);

            player2->atkQueue.cards[player2->atkQueue.front].atk = atkBonus(player2->atkQueue.cards[player2->atkQueue.front].type, 
            player1->atkQueue.cards[player1->atkQueue.front].type, player2->atkQueue.cards[player2->atkQueue.front]);

            getDamage2Atk(player1->atkQueue.cards[player1->atkQueue.front].atk, player2->atkQueue.cards[player2->atkQueue.front].atk, player1, player2, p1First, &rounds);
          } else if(p1Num == 1 && p2Num == 2) {
            player1->atkQueue.cards[player1->atkQueue.front].atk = atkBonus(player1->atkQueue.cards[player1->atkQueue.front].type, 
            player2->defQueue.cards[player2->defQueue.front].type, player1->atkQueue.cards[player1->atkQueue.front]);

            player2->defQueue.cards[player2->defQueue.front].def = defBonus(player1->atkQueue.cards[player1->atkQueue.front].type, 
            player2->defQueue.cards[player2->defQueue.front].type, player2->defQueue.cards[player2->defQueue.front]);

            getDamage1Atk(player1->atkQueue.cards[player1->atkQueue.front].atk, player2->defQueue.cards[player2->defQueue.front].def, player2, player1, player2, &rounds);

          } else if(p1Num == 2 && p2Num == 1) {

            player1->defQueue.cards[player1->defQueue.front].def = defBonus(player2->atkQueue.cards[player2->atkQueue.front].type, 
            player1->defQueue.cards[player1->defQueue.front].type, player1->defQueue.cards[player1->defQueue.front]);

            player2->atkQueue.cards[player2->atkQueue.front].atk = atkBonus(player2->atkQueue.cards[player2->atkQueue.front].type, 
            player1->defQueue.cards[player1->defQueue.front].type, player2->atkQueue.cards[player2->atkQueue.front]);

            getDamage1Atk(player2->atkQueue.cards[player2->atkQueue.front].atk, player1->defQueue.cards[player1->defQueue.front].def, player1, player1, player2, &rounds);

          } else if(p1Num == 2 && p2Num == 2) {
            printActivation(player1, &player1->defQueue);
            printActivation(player2, &player2->defQueue);
            printf("Both players are defending.\n");
            printf("No damage dealt.\n");
            printBattleData(player1, player2, &rounds);
          }
          
          removeBattleCards(&player1->atkQueue);
          removeBattleCards(&player1->defQueue);
          removeBattleCards(&player2->atkQueue);
          removeBattleCards(&player2->defQueue);
  
        if((player1->hp <= 0 || player2->hp <= 0) || (player1->handCount <= 0 || player2->handCount <= 0))
          battleEnded = true;
        }
        endBattle(player1, player2, rounds);
      }

    } else{
      printf("have not created players or added cards yet \n");
    }

    break;

    case 4:
      printf("quit game \n");
      exit(0);
      break;

    default:
      printf("not valid option \n");
      break;

    }
    *playersHaveCardsState = playersHaveCards;
    *playersCreatedState = playersCreated;
    *battleStartedState = battleStarted;
    *battleEndedState = battleEnded;
}




int main(void) {
  Player player1 = {0};
  Player player2 = {0};

  MonsterCard cardArr[60] = {0};

  bool playersHaveCards = false;
  bool playersCreated = false;
  bool battleStarted = false;
  bool battleEnded = false;

  srand((unsigned int)time(NULL));

  while(battleStarted == false) {
   createMenu();
   int choice = getUserInput();
   handleInput(choice, &player1, &player2, cardArr, &playersHaveCards, &playersCreated, &battleStarted, &battleEnded);
  }
  return 0;
}
