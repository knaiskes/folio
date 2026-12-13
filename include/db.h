#ifndef DB_H
#define DB_H

#include <sqlite3.h>

void logSqlError(const char *action, int rc, sqlite3 *db);

sqlite3* openDB(const char *filename);

int createTables(sqlite3 *db);

int insertBook(sqlite3 *db, const char *title);

void listBooks(sqlite3 *db);

int updateBookFolio(sqlite3 *db, const int id, const int folio);

int deleteBook(sqlite3 *db, int id);

#endif
