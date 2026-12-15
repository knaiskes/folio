#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "db.h"

void flushInput() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF);
}

int promptInt(const char *label) {
  int v;
  printf("%s: ", label);
  scanf("%d", &v);
  flushInput();
  return v;
}

void promptString(const char *label, char *buffer, size_t size) {
  printf("%s: ", label);
  fgets(buffer, size, stdin);
  buffer[strcspn(buffer, "\n")] = 0;
}

void menu() {
  printf("\n========== MENU ==========\n");
  printf("1: List Books\n");
  printf("2: Add Book\n");
  printf("3: Update Book Folio\n");
  printf("4: Delete Book\n");
  printf("0: Exit\n");
  printf("==========================\n");
}

int main() {
  const char *dbPath = "books.db";

  FILE *fp = fopen(dbPath, "rb");
  int dbExists = (fp != NULL);
  if (fp != NULL) {
    fclose(fp);
  }

  sqlite3 *db = openDB(dbPath);
  if (!db) return 1;

  if (!dbExists) {
    createTables(db);
  }

  int choice;
  int bookId;
  int folio;
  char title[100];

  while(1) {
    menu();

    choice = promptInt("Choose option");

    switch(choice) {
    case 0:
      printf("Exiting...\n");
      sqlite3_close(db);
      return 0;

    case 1:
      listBooks(db);
      break;

    case 2:
      promptString("Enter book title", title, sizeof(title));
      insertBook(db, title);
      break;

    case 3:
      bookId = promptInt("Enter book id");
      folio = promptInt("Enter book folio");
      updateBookFolio(db, bookId, folio);
      break;

    case 4:
      bookId = promptInt("Enter book id");
      deleteBook(db, bookId);
      break;

    default:
      printf("Invalid choice!\n");

    }

  }

  sqlite3_close(db);
  return 0;
}
