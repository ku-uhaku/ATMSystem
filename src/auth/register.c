#include <stdio.h>
#include <stdbool.h>
#include <sqlite3.h>
#include "header.h"

extern sqlite3 *db;

bool _do_register(User *user) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO users (name, password) VALUES (?, ?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, user->username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, user->password, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    bool success = false;

    if (rc == SQLITE_DONE) {
        user->id = (int)sqlite3_last_insert_rowid(db); 
        user->isAuth = true;
        success = true;
    }

    sqlite3_finalize(stmt);
    return success;
}

// Changed return type from 'void' to 'User'
User register_user(void) {
    User user;
    user.id = 0;
    user.isAuth = false;

    clear_screen(); 
    printf("===============! ATM !===============\n\n");
    printf(" -->> Please register : \n\n");
    printf("====================================\n");
    
    printf("User name : ");
    scanf("%49s", user.username);
    
    printf("Password  : ");
    scanf("%49s", user.password);

    if (_do_register(&user)) {
        user.isAuth = true;
    } else {
        printf("\nError: Could not register user (it might already exist).\n");
    }

    // Always return the user object. 
    // The calling function can check user.isAuth to see if it worked.
    return user; 
}