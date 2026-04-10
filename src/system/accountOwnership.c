#include "header.h"

static bool find_user_by_username(const char *username, int *user_id)
{
    sqlite3_stmt *stmt;
    const char *sql = "SELECT id FROM users WHERE name = ?;";
    int rc;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "User search prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        *user_id = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        return true;
    }

    if (rc != SQLITE_DONE)
    {
        fprintf(stderr, "User search failed: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
    return false;
}

static bool delete_account_record(int account_id, int user_id)
{
    sqlite3_stmt *stmt;
    const char *sql = "DELETE FROM records WHERE account_id = ? AND user_id = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Delete prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int(stmt, 1, account_id);
    sqlite3_bind_int(stmt, 2, user_id);
    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Delete failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return sqlite3_changes(db) > 0;
}

static bool update_account_owner(int account_id, int current_user_id,
    int new_user_id, const char *new_username)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "UPDATE records SET user_id = ?, user_name = ? "
        "WHERE account_id = ? AND user_id = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Ownership prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int(stmt, 1, new_user_id);
    sqlite3_bind_text(stmt, 2, new_username, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, account_id);
    sqlite3_bind_int(stmt, 4, current_user_id);
    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Ownership update failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return sqlite3_changes(db) > 0;
}

void remove_existing_account(User *user)
{
    int account_id;
    char confirm[10];

    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Remove existing account:\n\n");
    printf("====================================\n");
    get_records(user);
    printf("\n");

    account_id = select_account_id(user);
    prompt_input("Type yes to remove this account: ", confirm, sizeof(confirm));
    if (strcmp(confirm, "yes") != 0)
    {
        printf("Account removal canceled.\n");
        enter_to_continue();
        return;
    }

    if (delete_account_record(account_id, user->id))
    {
        printf("Account removed successfully.\n");
    }
    else
    {
        printf("Failed to remove account.\n");
    }

    enter_to_continue();
}

void transfer_account_ownership(User *user)
{
    int account_id;
    int new_user_id;
    char new_username[50];

    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Transfer account ownership:\n\n");
    printf("====================================\n");
    get_records(user);
    printf("\n");

    account_id = select_account_id(user);
    prompt_validated_input("Enter the new owner's username: ",
        "Username is required.", new_username, sizeof(new_username),
        validation_required);

    if (strcmp(new_username, user->username) == 0)
    {
        printf("You already own this account.\n");
        enter_to_continue();
        return;
    }

    if (!find_user_by_username(new_username, &new_user_id))
    {
        printf("User not found.\n");
        enter_to_continue();
        return;
    }

    if (update_account_owner(account_id, user->id, new_user_id, new_username))
    {
        printf("Account ownership transferred successfully.\n");
    }
    else
    {
        printf("Failed to transfer account ownership.\n");
    }

    enter_to_continue();
}
