#include "header.h"

static void print_account_details(User *user, int account_id)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "SELECT id, account_id, date_created, country, phone, balance, "
        "account_type FROM records WHERE account_id = ? AND user_id = ?;";
    int rc;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Details prepare failed: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, account_id);
    sqlite3_bind_int(stmt, 2, user->id);
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        printf("=============== Account Details ===============\n\n");
        printf("Record ID      : %d\n", sqlite3_column_int(stmt, 0));
        printf("Account ID     : %d\n", sqlite3_column_int(stmt, 1));
        printf("Date Created   : %s\n",
            (const char *)sqlite3_column_text(stmt, 2));
        printf("Country        : %s\n",
            (const char *)sqlite3_column_text(stmt, 3));
        printf("Phone          : %s\n",
            (const char *)sqlite3_column_text(stmt, 4));
        printf("Balance        : %.2f\n", sqlite3_column_double(stmt, 5));
        printf("Account Type   : %s\n",
            (const char *)sqlite3_column_text(stmt, 6));
    }
    else if (rc == SQLITE_DONE)
    {
        printf("Account not found.\n");
    }
    else
    {
        fprintf(stderr, "Details query failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
}

void check_account(User *user)
{
    int account_id;

    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Check account details :\n\n");
    printf("====================================\n");
    get_records(user);
    printf("\n");

    account_id = select_account_id(user);
    print_account_details(user, account_id);
    enter_to_continue();
}
