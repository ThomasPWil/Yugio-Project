#include "player.h"
#include "card.h"
#include <string.h>

Queue *createQueue() { //creates and initializes queue
    Queue *newQueue = malloc(sizeof(Queue));
    
    if(newQueue == NULL) {
        printf("Memory Allocation Failed\n");
        return NULL;
    }

    newQueue->front = 0;
    newQueue->rear = -1;
    newQueue->size = 0;
    
    return newQueue;
}

int isEmpty(Queue *q) { //checks if a queue is empty
    return q == NULL || q->size == 0;
}

int isFull(Queue *q) { //checks if a queue is full
    return q->size == 30;
}

void enqueue(Queue* q, MonsterCard card) {
    if (q == NULL) return;
    if (q->size == 30) {
        printf("Queue is full!\n");
        return;
    }

    q->rear = (q->rear + 1) % 30;
    q->cards[q->rear] = card;
    q->size++;
}

MonsterCard dequeue(Queue *q) {
    MonsterCard card = {0};
    if(q == NULL) return card;

    if(q->size == 0) {
        printf("Queue is empty!\n");
        return card;
    }

    card = q->cards[q->front];
    q->front = (q->front + 1) % 30;
    q->size--;

    return card;
}

void queueHand(Player *player) {
  if(player == NULL) return;
  // draw 5 cards into player 1 and player 2 hands
  // move cards from deck array into hand array
   
   while (player->handCount < 5 && player->deck.top > 0) {
      player->deck.top--;
      player->hand[player->handCount] = player->deck.cards[player->deck.top];
      player->handCount++;
    }
 
}

void drawCard(Player *player)
{ 
  if(player == NULL || player->deck.top <= 0 || player->handCount >= 5) return;
  player->deck.top--;
  player->hand[player->handCount] = player->deck.cards[player->deck.top];
  player->handCount++;

}

int handleCardFile(MonsterCard cardArr[60]) {
  if(cardArr == NULL) return 0;
  FILE *cards = fopen("cards.txt", "r");
  char name[100];
  int attack;
  int defense;
  char type[100];

  int curr = 0;
  
  if(cards == NULL)
  {
    printf("could not find cards file");
    return 0;
  }
  
  while (curr < 30 && fscanf(cards, " %99[^,],%d,%d,%49[^\r\n]", name, &attack, &defense, type) == 4) {
      cardArr[curr] = makeCard(name, attack, defense, type);
      curr++;
  }

    fclose(cards);
    return curr;
}

void populateDeck(Deck *deck, MonsterCard cardArr[60])
{
  if(deck == NULL || cardArr == NULL) return;
  int numCards = handleCardFile(cardArr);
  // use for loop and have an array of cards
  for(int i = 0; i < numCards; i++)
  {
   deck->cards[i] = cardArr[i];
  }

  for(int i = numCards - 1; i > 0; i--)
  {
    int j = rand() % (i + 1);

    MonsterCard temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }

  deck->top = numCards;
}

void createPlayers(Player *player1, Player *player2)
{
  if(player1 == NULL || player2 == NULL)
    return;
  
  memset(player1, 0, sizeof(*player1));
  
  memset(player2, 0, sizeof(*player2));
  
  strcpy(player1->name, "Player 1");
  strcpy(player2->name, "Player 2");
  
  player1->hp = 8000;
  player2->hp = 8000;
  
  Queue *p1Atk = createQueue();
  Queue *p1Def = createQueue();
  
  Queue *p2Atk = createQueue();
  Queue *p2Def = createQueue();
  
  if(p1Atk == NULL || p1Def == NULL || p2Atk == NULL || p2Def == NULL) {
    free(p1Atk);
    free(p1Def);
    free(p2Atk);
    free(p2Def);
    printf("Could not initialize player queues.\n");
    return;
  }
  
  player1->atkQueue = *p1Atk;
  player1->defQueue = *p1Def;
  player2->atkQueue = *p2Atk;
  player2->defQueue = *p2Def;
  
  free(p1Atk);
  free(p1Def);
  free(p2Atk);
  free(p2Def);
}
