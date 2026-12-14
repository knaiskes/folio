#include <stdio.h>
#include <stdlib.h>
#include "db.h"

void logSqlError(const char *action, int rc, sqlite3 *db) {
  if (rc != SQLITE_OK && rc != SQLITE_DONE && rc != SQLITE_ROW) {
    printf("[SQL ERROR] %s: %s (code %d)\n", action, sqlite3_errmsg(db), rc);
  }
}

sqlite3* openDB(const char *filename) {
  sqlite3 *db = NULL;
  int rc = sqlite3_open(filename, &db);

  if (rc != SQLITE_OK) {
    printf("Could not open DB: %s\n", sqlite3_errmsg(db));
    return NULL;
  }

  sqlite3_exec(db, "PRAGMA foreign_keys = ON;", NULL, NULL, NULL);

  printf("Opened DB: %s\n", filename);
  return db;
}

int createTables(sqlite3 *db) {
  const char *sql =
    "CREATE TABLE IF NOT EXISTS Books ("
    "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  title TEXT NOT NULL,"
    "  folio INTEGER DEFAULT 0 NOT NULL"
    ");";

  char *errMsg = NULL;
  int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

  if(rc != SQLITE_OK) {
    printf("Table creation error: %s\n", errMsg);
    sqlite3_free(errMsg);
    return rc;
  }

  printf("Tables created\n");
  return SQLITE_OK;
}

int insertBook(sqlite3 *db, const char *title) {
  const char *sql = "INSERT INTO Books(title) VALUES(?);";

  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  logSqlError("prepare insert book", rc, db);
  if(rc != SQLITE_OK) return rc;

  sqlite3_bind_text(stmt, 1, title, -1, SQLITE_STATIC);

  rc = sqlite3_step(stmt);
  logSqlError("execute insert book", rc, db);

  sqlite3_finalize(stmt);
  return rc == SQLITE_DONE ? SQLITE_OK : rc;
}

int updateBookFolio(sqlite3 *db, const int id, const int folio) {
  const char *sql = "UPDATE Books SET folio = ? WHERE id = ?;";

  sqlite3_stmt *stmt;

  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  logSqlError("prepare update book", rc, db);
  if(rc != SQLITE_OK) return rc;

  sqlite3_bind_int(stmt, 1, folio);
  sqlite3_bind_int(stmt, 2, id);

  rc = sqlite3_step(stmt);
  logSqlError("execute update book folio", rc, db);

  sqlite3_finalize(stmt);
  return rc == SQLITE_DONE ? SQLITE_OK : rc;
}

int deleteBook(sqlite3 *db, int id) {
  const char *sql = "DELETE FROM Books WHERE id = ?;";

  sqlite3_stmt *stmt;

  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  logSqlError("prepare delete book", rc, db);
  if(rc != SQLITE_OK) return rc;

  sqlite3_bind_int(stmt, 1, id);

  rc = sqlite3_step(stmt);
  logSqlError("execute delete book", rc, db);

  sqlite3_finalize(stmt);
  return rc == SQLITE_DONE ? SQLITE_OK : rc;
}

void listBooks(sqlite3 *db) {
  const char *sql = "SELECT id, title, folio FROM Books ORDER BY id;";

  sqlite3_stmt *stmt;
  int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
  logSqlError("prepare books list", rc, db);
  if(rc != SQLITE_OK) return;

  printf("\n--- Books ---\n");

  while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
    printf("%d: %s %s\n",
	   sqlite3_column_int(stmt, 0),
	   sqlite3_column_text(stmt, 1),
	   sqlite3_column_text(stmt, 2)
	  );
  }

  sqlite3_finalize(stmt);
}
