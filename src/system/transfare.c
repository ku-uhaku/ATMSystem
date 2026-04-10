#include "header.h"

static bool validation_amount(const char *amount_text)
{
    size_t i;
    int dots;

    if (amount_text == NULL || amount_text[0] == '\0')
    {
        return false;
    }
    dots = 0;
    for (i = 0; amount_text[i] != '\0'; i++)
    {
        if (amount_text[i] == '.')
        {
            dots++;
            if (dots > 1)
            {
                return false;
            }
        }
        else if (!isdigit((unsigned char)amount_text[i]))
        {
            return false;
        }
    }
    return atof(amount_text) > 0.0;
}

static int select_transaction_type(void)
{
    int choice;

    while (1)
    {
        printf("Do you want:\n");
        printf("[ 1 ] Withdraw\n");
        printf("[ 2 ] Deposit\n");
        printf(">> Insert your option : ");
        scanf("%d", &choice);
        if (choice == 1 || choice == 2)
        {
            return choice;
        }
        printf("Invalid option. Please try again.\n");
    }
}

static double read_transaction_amount(void)
{
    char amount_text[50];

    while (1)
    {
        printf("Insert the amount: ");
        scanf("%49s", amount_text);
        amount_text[sizeof(amount_text) - 1] = '\0';
        if (validation_amount(amount_text))
        {
            return atof(amount_text);
        }
        printf("Invalid amount. Use digits only.\n");
    }
}

static bool get_account_balance(int account_id, int user_id, double *balance)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "SELECT balance FROM records WHERE account_id = ? AND user_id = ?;";
    int rc;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Balance prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }
    sqlite3_bind_int(stmt, 1, account_id);
    sqlite3_bind_int(stmt, 2, user_id);
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        *balance = sqlite3_column_double(stmt, 0);
        sqlite3_finalize(stmt);
        return true;
    }
    if (rc != SQLITE_DONE)
    {
        fprintf(stderr, "Balance query failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
    return false;
}

static bool update_balance(int account_id, int user_id, double new_balance)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "UPDATE records SET balance = ? WHERE account_id = ? AND user_id = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Transaction prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }
    sqlite3_bind_double(stmt, 1, new_balance);
    sqlite3_bind_int(stmt, 2, account_id);
    sqlite3_bind_int(stmt, 3, user_id);
    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Transaction failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }
    sqlite3_finalize(stmt);
    return sqlite3_changes(db) > 0;
}

void make_transfare(User *user)
{
    int account_id;
    int transaction_type;
    double current_balance;
    double amount;
    double new_balance;

    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Make transfare :\n\n");
    printf("====================================\n");
    get_records(user);
    printf("\n");

    account_id = select_account_id(user);
    transaction_type = select_transaction_type();
    amount = read_transaction_amount();

    if (!get_account_balance(account_id, user->id, &current_balance))
    {
        printf("Failed to load account balance.\n");
        enter_to_continue();
        return;
    }

    if (transaction_type == 1)
    {
        if (amount > current_balance)
        {
            printf("Insufficient balance.\n");
            enter_to_continue();
            return;
        }
        new_balance = current_balance - amount;
        if (update_balance(account_id, user->id, new_balance))
        {
            printf("Withdraw completed successfully.\n");
            printf("New balance: %.2f\n", new_balance);
        }
        else
        {
            printf("Failed to complete withdraw.\n");
        }
    }
    else
    {
        new_balance = current_balance + amount;
        if (update_balance(account_id, user->id, new_balance))
        {
            printf("Deposit completed successfully.\n");
            printf("New balance: %.2f\n", new_balance);
        }
        else
        {
            printf("Failed to complete deposit.\n");
        }
    }
    enter_to_continue();
}
