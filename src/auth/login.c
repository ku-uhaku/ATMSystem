#include <stdio.h>
#include <stdbool.h>
#include <sqlite3.h>
#include <string.h>
#include "header.h"

extern sqlite3 *db;

bool _do_login(User *user) {
    sqlite3_stmt *stmt;
    // Query to find a user where both name and password match
    const char *sql = "SELECT id FROM users WHERE name = ? AND password = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Login prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    // Bind the input values to the placeholders
    sqlite3_bind_text(stmt, 1, user->username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, user->password, -1, SQLITE_STATIC);

    // Try to find the user
    int rc = sqlite3_step(stmt);
    bool success = false;

    if (rc == SQLITE_ROW) {
        // Match found! Get the ID from the first column (index 0)
        user->id = sqlite3_column_int(stmt, 0);
        user->isAuth = true;
        success = true;
    } else {
        // No match found (SQLITE_DONE means it finished searching with no results)
        user->isAuth = false;
        success = false;
    }

    sqlite3_finalize(stmt);
    return success;
}

User 

login_user(void) {
    User user;
    user.id = 0;
    user.isAuth = false;

    clear_screen(); 
    printf("===============! ATM !===============\n\n");
    printf(" -->> Please Login : \n\n");
    printf("====================================\n");
    
    printf("User name : ");
    scanf("%49s", user.username);
    
    printf("Password  : ");
    scanf("%49s", user.password);

    if (_do_login(&user)) {
        printf("\nLogin Successful! Welcome back, %49s.\n", user.username);
    } else {
        printf("\nError: Invalid username or password.\n");
    }

    return user;
}