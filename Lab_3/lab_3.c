#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTIONS 10
#define MAX_LENGTH 50

int main() {

  char nonTerminal;

  char productions[MAX_PRODUCTIONS][MAX_LENGTH];
  char alpha[MAX_PRODUCTIONS][MAX_LENGTH];
  char beta[MAX_PRODUCTIONS][MAX_LENGTH];

  int totalProductions;
  int alphaCount = 0;
  int betaCount = 0;

  bool leftRecursionFound = false;

  printf("=====================================\n");
  printf("     LEFT RECURSION ELIMINATION\n");
  printf("=====================================\n");

  printf("Enter Non-Terminal: ");
  scanf(" %c", &nonTerminal);

  printf("Enter Number of Productions: ");
  scanf("%d", &totalProductions);

  printf("\nEnter Productions:\n");

  for (int i = 0; i < totalProductions; i++) {

    printf("Production %d: ", i + 1);
    scanf("%s", productions[i]);

    if (productions[i][0] == nonTerminal) {

      leftRecursionFound = true;

      strcpy(alpha[alphaCount], productions[i] + 1);
      alphaCount++;
    } else {

      strcpy(beta[betaCount], productions[i]);
      betaCount++;
    }
  }

  if (!leftRecursionFound) {

    printf("\nNo Left Recursion Found.\n");

    printf("%c -> ", nonTerminal);

    for (int i = 0; i < totalProductions; i++) {
      printf("%s", productions[i]);

      if (i != totalProductions - 1)
        printf(" | ");
    }

    printf("\n");
    return 0;
  }

  printf("\n=====================================\n");
  printf("Grammar After Removing Left Recursion\n");
  printf("=====================================\n");

  printf("%c  -> ", nonTerminal);

  for (int i = 0; i < betaCount; i++) {

    printf("%s%c'", beta[i], nonTerminal);

    if (i != betaCount - 1)
      printf(" | ");
  }

  printf("\n");

  printf("%c' -> ", nonTerminal);

  for (int i = 0; i < alphaCount; i++) {

    printf("%s%c' | ", alpha[i], nonTerminal);
  }

  printf("ε\n");

  return 0;
}
