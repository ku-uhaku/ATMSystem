#include "header.h"

static bool do_register(User *user)
{
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO users (name, password) VALUES (?, ?);";
    int rc;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Register prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_text(stmt, 1, user->username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, user->password, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_DONE)
    {
        user->id = (int)sqlite3_last_insert_rowid(db);
        user->isAuth = true;
    }
    else
    {
        user->isAuth = false;
    }

    sqlite3_finalize(stmt);
    return user->isAuth;
}

User register_user(void)
{
    User user;

    memset(&user, 0, sizeof(user));
    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Please register:\n\n");
    printf("====================================\n");

    prompt_validated_input("User name : ", "Username is required.",
        user.username, sizeof(user.username), validation_required);
    prompt_validated_input("Password  : ", "Password is required.",
        user.password, sizeof(user.password), validation_required);

    if (!do_register(&user))
    {
        printf("\nCould not register user. The username may already exist.\n");
    }

    return user;
}
