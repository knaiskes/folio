#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "db.h"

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
}
