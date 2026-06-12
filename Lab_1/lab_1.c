#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

/* Prints a token in a clean format */
void printToken(const char *lexeme, const char *tokenType) {
  printf("%-20s --> %s\n", lexeme, tokenType);
}

/* Checks for double-character operators */
int isDoubleOperator(char first, char second) {
  char op[3] = {first, second, '\0'};

  return strcmp(op, "==") == 0 || strcmp(op, "!=") == 0 ||
         strcmp(op, "<=") == 0 || strcmp(op, ">=") == 0 ||
         strcmp(op, "&&") == 0 || strcmp(op, "||") == 0 ||
         strcmp(op, "++") == 0 || strcmp(op, "--") == 0;
}

/* Checks if a word is a keyword */
int isKeyword(const char *word) {
  return strcmp(word, "int") == 0 || strcmp(word, "float") == 0 ||
         strcmp(word, "char") == 0;
}

int main() {

  FILE *file = fopen("../file.txt", "r");

  if (file == NULL) {
    printf("Error: File.txt not found!\n");
    return 1;
  }

  char currentChar;
  char nextChar;
  char buffer[MAX_LEN];
  int index;

  printf("\n========================================\n");
  printf("        SIMPLE LEXICAL ANALYZER\n");
  printf("========================================\n\n");

  while ((currentChar = fgetc(file)) != EOF) {

    /* Ignore spaces, tabs and new lines */
    if (isspace(currentChar))
      continue;

    /* ---------- IDENTIFIER / KEYWORD ---------- */
    if (isalpha(currentChar)) {

      index = 0;

      while (isalpha(currentChar) || isdigit(currentChar)) {
        buffer[index++] = currentChar;
        currentChar = fgetc(file);
      }

      buffer[index] = '\0';

      if (currentChar != EOF)
        ungetc(currentChar, file);

      if (isKeyword(buffer))
        printToken(buffer, "KEYWORD");
      else
        printToken(buffer, "IDENTIFIER");
    }

    /* ---------- NUMBER ---------- */
    else if (isdigit(currentChar)) {

      index = 0;

      while (isdigit(currentChar)) {
        buffer[index++] = currentChar;
        currentChar = fgetc(file);
      }

      buffer[index] = '\0';

      if (currentChar != EOF)
        ungetc(currentChar, file);

      printToken(buffer, "NUMBER");
    }

    /* ---------- OPERATOR ---------- */
    else if (strchr("+-*/%=<>!&|^", currentChar)) {

      nextChar = fgetc(file);

      char op[3];

      if (isDoubleOperator(currentChar, nextChar)) {
        op[0] = currentChar;
        op[1] = nextChar;
        op[2] = '\0';
      } else {
        op[0] = currentChar;
        op[1] = '\0';

        if (nextChar != EOF)
          ungetc(nextChar, file);
      }

      printToken(op, "OPERATOR");
    }

    /* ---------- DELIMITER ---------- */
    else if (strchr(";,()", currentChar)) {

      char delimiter[2] = {currentChar, '\0'};
      printToken(delimiter, "DELIMITER");
    }

    /* ---------- UNKNOWN ---------- */
    else {
      char unknown[2] = {currentChar, '\0'};
      printToken(unknown, "UNKNOWN");
    }
  }

  printf("\n========================================\n");

  fclose(file);
  return 0;
}
