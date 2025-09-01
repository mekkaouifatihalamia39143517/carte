#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000   // عدد المحاكاة

// Card values ​​(2..Ace)
typedef enum {
    TWO=2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN,
    JACK, QUEEN, KING, ACE
} Value;

// Types
typedef enum {
    CLUBS, DIAMONDS, HEARTS, SPADES
} Suit;

// Card structure
typedef struct {
    Value value;
    Suit suit;
} Card;


Card deck[52];

// Surface preparation
void init_deck() {
    int i = 0;
    for (int s=0; s<4; s++) {
        for (int v=TWO; v<=ACE; v++) {
            deck[i].suit = (Suit)s;
            deck[i].value = (Value)v;
            i++;
        }
    }
}

// Fisher–Yates mixing
void shuffle_deck() {
    for (int i=51; i>0; i--) {
        int j = rand() % (i+1);
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

// Hand analysis (7 cards)
int classify_hand(Card hand[7]) {
    int counts[15] = {0}; // For each value, how many times will it appear?
    for (int i=0; i<7; i++) {
        counts[hand[i].value]++;
    }

    int pairs = 0, threes = 0, fours = 0;
    for (int v=TWO; v<=ACE; v++) {
        if (counts[v] == 2) pairs++;
        else if (counts[v] == 3) threes++;
        else if (counts[v] == 4) fours++;
    }

    if (fours == 1) return 4;             // Four of a Kind
    if (threes == 1 && pairs >= 1) return 3; // Full House
    if (threes == 1) return 2;            // Three of a Kind
    if (pairs >= 2) return 1;             // Two Pairs
    if (pairs == 1) return 0;             // One Pair
    return -1;                            // High Card
}

int main() {
    srand(time(NULL));

    long long total = 0;
    long long countPair=0, countTwoPair=0, countThree=0, countFull=0, countFour=0;

    for (long long t=0; t<N; t++) {
        init_deck();
        shuffle_deck();

        Card hand[7];
        for (int i=0; i<7; i++) hand[i] = deck[i];

        int cat = classify_hand(hand);
        if (cat == 0) countPair++;
        else if (cat == 1) countTwoPair++;
        else if (cat == 2) countThree++;
        else if (cat == 3) countFull++;
        else if (cat == 4) countFour++;

        total++;
    }

    printf("After %d simulated hands:\n", N);
    printf("One Pair       = %.6f\n", (double)countPair/total);
    printf("Two Pairs      = %.6f\n", (double)countTwoPair/total);
    printf("Three of a Kind= %.6f\n", (double)countThree/total);
    printf("Full House     = %.6f\n", (double)countFull/total);
    printf("Four of a Kind = %.6f\n", (double)countFour/total);

    return 0;
}
