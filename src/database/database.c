#include "header.h"

sqlite3 *db = NULL;

// New and improved execute_sql using prepared statements
void execute_sql(const char *sql) {
    sqlite3_stmt *stmt;

    // 1. Prepare: Compiles the SQL string into a virtual machine instruction
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }

    // 2. Step: Runs the compiled SQL. 
    // For CREATE/INSERT/UPDATE, we expect SQLITE_DONE
    rc = sqlite3_step(stmt);
    
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
    }

    // 3. Finalize: Destroys the statement object to prevent memory leaks
    sqlite3_finalize(stmt);
}

void _user_table() {
    const char *sql = "CREATE TABLE IF NOT EXISTS users ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "name TEXT NOT NULL UNIQUE,"
                      "password TEXT NOT NULL);";
    execute_sql(sql);
}

void _records_table() {
    const char *sql = "CREATE TABLE IF NOT EXISTS records ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "user_id INTEGER,"
                      "user_name TEXT,"
                      "account_id INTEGER UNIQUE,"
                      "date_created DATE,"
                      "country TEXT,"
                      "phone TEXT,"
                      "balance REAL,"
                      "account_type TEXT,"
                      "FOREIGN KEY(user_id) REFERENCES users(id));";
    execute_sql(sql);
}

void init_database_tables() {
    _user_table(); 
    _records_table(); 
}

void connection(void) {
    int rc = sqlite3_open("atm.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    init_database_tables();
}