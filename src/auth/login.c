#include "header.h"

static bool do_login(User *user)
{
    sqlite3_stmt *stmt;
    const char *sql = "SELECT id FROM users WHERE name = ? AND password = ?;";
    int rc;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Login prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_text(stmt, 1, user->username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, user->password, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        user->id = sqlite3_column_int(stmt, 0);
        user->isAuth = true;
    }
    else
    {
        user->isAuth = false;
    }

    sqlite3_finalize(stmt);
    return user->isAuth;
}

User login_user(void)
{
    User user;

    memset(&user, 0, sizeof(user));
    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Please login:\n\n");
    printf("====================================\n");

    prompt_validated_input("User name : ", "Username is required.",
        user.username, sizeof(user.username), validation_required);
    prompt_validated_input("Password  : ", "Password is required.",
        user.password, sizeof(user.password), validation_required);

    if (do_login(&user))
    {
        printf("\nLogin successful. Welcome back, %s.\n", user.username);
    }
    else
    {
        printf("\nInvalid username or password.\n");
    }

    return user;
}
