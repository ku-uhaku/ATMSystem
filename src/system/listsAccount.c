#include "header.h"

static void print_list_header(User *user)
{
    printf("=============== List Accounts ===============\n\n");
    printf("All accounts for user %s\n\n", user->username);
    printf("=============================================\n");
    printf("ID | Account ID | Date | Country | Phone | Balance | Type\n");
    printf("=============================================\n");
}

void get_records(User *user)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "SELECT id, account_id, date_created, country, phone, balance, "
        "account_type FROM records WHERE user_id = ? ORDER BY id;";
    int rc;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Select prepare failed: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_int(stmt, 1, user->id);
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        printf("%d | %d | %s | %s | %s | %.2f | %s\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_int(stmt, 1),
            (const char *)sqlite3_column_text(stmt, 2),
            (const char *)sqlite3_column_text(stmt, 3),
            (const char *)sqlite3_column_text(stmt, 4),
            sqlite3_column_double(stmt, 5),
            (const char *)sqlite3_column_text(stmt, 6));
    }

    if (rc != SQLITE_DONE)
    {
        fprintf(stderr, "Select failed: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
}

void list_accounts(User *user)
{
    clear_screen();
    print_list_header(user);
    get_records(user);
    enter_to_continue();
}
