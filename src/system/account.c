#include "header.h"

static int choose_account_type(void)
{
    const char *account_types[] = {
        "saving",
        "current",
        "fixed01",
        "fixed02",
        "fixed03"
    };
    size_t total;
    size_t i;
    int choice;

    total = sizeof(account_types) / sizeof(account_types[0]);
    while (1)
    {
        printf("Choose account type:\n");
        for (i = 0; i < total; i++)
        {
            printf(">> [ %zu ] %s\n", i + 1, account_types[i]);
        }
        choice = prompt_int_in_range("Enter your choice : ", 1, (int)total);
        return choice;
    }
}

static bool insert_record(const Record *record)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "INSERT INTO records "
        "(user_id, user_name, account_id, date_created, country, phone, "
        "balance, account_type) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Insert prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int(stmt, 1, record->user_id);
    sqlite3_bind_text(stmt, 2, record->username, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, record->account_id);
    sqlite3_bind_text(stmt, 4, record->date_created, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, record->country, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 6, record->phone, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 7, atof(record->balance));
    sqlite3_bind_text(stmt, 8, record->account_type, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Insert failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

static void collect_record_data(User *user, Record *record)
{
    const char *account_types[] = {
        "saving",
        "current",
        "fixed01",
        "fixed02",
        "fixed03"
    };
    char account_id_input[50];
    int account_type_choice;

    memset(record, 0, sizeof(*record));
    record->user_id = user->id;
    strncpy(record->username, user->username, sizeof(record->username) - 1);
    record->username[sizeof(record->username) - 1] = '\0';

    prompt_validated_input("Enter today's date (mm/dd/yyyy): ",
        "Invalid date. Please use mm/dd/yyyy.",
        record->date_created, sizeof(record->date_created), validation_date);
    prompt_validated_input("Enter account number: ",
        "Invalid account number. Use digits only.",
        account_id_input, sizeof(account_id_input), validation_account_id);
    prompt_validated_input("Enter the country: ", "Country is required.",
        record->country, sizeof(record->country), validation_required);
    prompt_validated_input("Enter the phone: ", "Phone is required.",
        record->phone, sizeof(record->phone), validation_required);
    prompt_validated_input("Enter amount to deposit: ",
        "Invalid amount. Use digits only.",
        record->balance, sizeof(record->balance), validation_amount);

    account_type_choice = choose_account_type();
    strncpy(record->account_type, account_types[account_type_choice - 1],
        sizeof(record->account_type) - 1);
    record->account_type[sizeof(record->account_type) - 1] = '\0';
    record->account_id = atoi(account_id_input);
}

void create_new_account(User *user)
{
    Record record;

    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Create new account:\n\n");
    printf("====================================\n");

    collect_record_data(user, &record);
    if (insert_record(&record))
    {
        printf("Account created successfully.\n");
    }
    else
    {
        printf("Failed to create account.\n");
    }
    enter_to_continue();
}
