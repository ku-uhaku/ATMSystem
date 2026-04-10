#include "header.h"

static bool validation_required(const char *value)
{
    return value != NULL && value[0] != '\0';
}

static bool validation_balance(const char *balance)
{
    size_t i;
    int dots;

    if (!validation_required(balance))
    {
        return false;
    }
    dots = 0;
    for (i = 0; balance[i] != '\0'; i++)
    {
        if (balance[i] == '.')
        {
            dots++;
            if (dots > 1)
            {
                return false;
            }
        }
        else if (!isdigit((unsigned char)balance[i]))
        {
            return false;
        }
    }
    return true;
}

static void enter_field(const char *prompt, const char *err, char *buffer,
    size_t size, bool (*validate)(const char *))
{
    while (1)
    {
        printf("%s ", prompt);
        scanf("%49s", buffer);
        buffer[size - 1] = '\0';
        if (validate == NULL || validate(buffer))
        {
            break;
        }
        printf("%s\n", err);
    }
}

static void choose_account_type(Record *record)
{
    const char *account_types[] = {
        "saving",
        "current",
        "fixed01",
        "fixed02",
        "fixed03"
    };
    int choice;
    size_t total;
    size_t i;

    total = sizeof(account_types) / sizeof(account_types[0]);
    while (1)
    {
        printf("Choose type of the account:\n");
        for (i = 0; i < total; i++)
        {
            printf(">> [ %zu ] %s\n", i + 1, account_types[i]);
        }
        printf("Enter your choice : ");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= (int)total)
        {
            strncpy(record->account_type, account_types[choice - 1],
                sizeof(record->account_type) - 1);
            return;
        }
        printf("Invalid choice. Please try again.\n");
    }
}

static bool insert_record(const Record *record)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "INSERT INTO records "
        "(user_id, user_name, account_id, date_created, country, phone, balance, account_type) "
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
    char account_id_input[50];

    record->user_id = user->id;
    strncpy(record->username, user->username, sizeof(record->username) - 1);
    enter_field("Enter today's date (mm/dd/yyyy):",
        "Invalid date. Please use mm/dd/yyyy.",
        record->date_created, sizeof(record->date_created), validation_date);
    enter_field("Enter account number:",
        "Invalid account number. Use digits only.",
        account_id_input, sizeof(account_id_input), validation_account_id);
    enter_field("Enter the country:",
        "Country is required.",
        record->country, sizeof(record->country), validation_required);
    enter_field("Enter the phone:",
        "Phone is required.",
        record->phone, sizeof(record->phone), validation_required);
    enter_field("Enter amount to deposit:",
        "Invalid amount. Use digits only.",
        record->balance, sizeof(record->balance), validation_balance);
    choose_account_type(record);
    record->account_id = atoi(account_id_input);
}

void create_new_account(User *user)
{
    Record record;

    memset(&record, 0, sizeof(record));
    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Create new account :\n\n");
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
