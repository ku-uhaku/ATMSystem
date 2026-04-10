#include "header.h"

sqlite3 *db = NULL;

static bool execute_sql(const char *sql)
{
    sqlite3_stmt *stmt;
    int rc;

    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return false;
    }

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

static bool create_user_table(void)
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL UNIQUE,"
        "password TEXT NOT NULL"
        ");";

    return execute_sql(sql);
}

static bool create_records_table(void)
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS records ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER,"
        "user_name TEXT,"
        "account_id INTEGER UNIQUE,"
        "date_created DATE,"
        "country TEXT,"
        "phone TEXT,"
        "balance REAL,"
        "account_type TEXT,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";

    return execute_sql(sql);
}

void connection(void)
{
    int rc;

    rc = sqlite3_open("atm.db", &db);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    if (!create_user_table() || !create_records_table())
    {
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
}
