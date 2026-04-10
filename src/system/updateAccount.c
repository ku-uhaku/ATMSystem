#include "header.h"

static bool validation_required(const char *value)
{
    return value != NULL && value[0] != '\0';
}

bool check_account_by_id(int account_id, int user_id)
{
    sqlite3_stmt *stmt;
    const char *sql =
        "SELECT 1 FROM records WHERE account_id = ? AND user_id = ?;";
    int rc;
    bool found;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Check prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }
    sqlite3_bind_int(stmt, 1, account_id);
    sqlite3_bind_int(stmt, 2, user_id);
    rc = sqlite3_step(stmt);
    found = (rc == SQLITE_ROW);
    if (rc != SQLITE_ROW && rc != SQLITE_DONE)
    {
        fprintf(stderr, "Check failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
    return found;
}

int select_account_id(User *user)
{
    char account_id_input[50];
    int account_id;

    while (1)
    {
        printf("Enter account number: ");
        scanf("%49s", account_id_input);
        account_id_input[sizeof(account_id_input) - 1] = '\0';
        if (!validation_account_id(account_id_input))
        {
            printf("Invalid account number. Use digits only.\n");
            continue;
        }
        account_id = atoi(account_id_input);
        if (check_account_by_id(account_id, user->id))
        {
            return account_id;
        }
        printf("You have no access to this account.\n");
    }
}

static int select_updated_field(void)
{
    int choice;

    while (1)
    {
        printf("What information do you want to update?\n\n");
        printf("[ 1 ] Update account number\n");
        printf("[ 2 ] Update country\n");
        printf("[ 3 ] Update phone\n");
        printf(">> Insert your option : ");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= 3)
        {
            return choice;
        }
        printf("Invalid option. Please try again.\n");
    }
}

static bool account_id_available(int account_id)
{
    sqlite3_stmt *stmt;
    const char *sql = "SELECT 1 FROM records WHERE account_id = ?;";
    int rc;
    bool available;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Availability prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }
    sqlite3_bind_int(stmt, 1, account_id);
    rc = sqlite3_step(stmt);
    available = (rc == SQLITE_DONE);
    if (rc != SQLITE_ROW && rc != SQLITE_DONE)
    {
        fprintf(stderr, "Availability check failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);
    return available;
}

static bool update_account_field_int(int account_id, int user_id,
    const char *field_name, int new_value)
{
    sqlite3_stmt *stmt;
    char sql[128];

    snprintf(sql, sizeof(sql),
        "UPDATE records SET %s = ? WHERE account_id = ? AND user_id = ?;",
        field_name);
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Update prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }
    sqlite3_bind_int(stmt, 1, new_value);
    sqlite3_bind_int(stmt, 2, account_id);
    sqlite3_bind_int(stmt, 3, user_id);
    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Update failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }
    sqlite3_finalize(stmt);
    return sqlite3_changes(db) > 0;
}

static bool update_account_field_text(int account_id, int user_id,
    const char *field_name, const char *new_value)
{
    sqlite3_stmt *stmt;
    char sql[128];

    snprintf(sql, sizeof(sql),
        "UPDATE records SET %s = ? WHERE account_id = ? AND user_id = ?;",
        field_name);
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Update prepare failed: %s\n", sqlite3_errmsg(db));
        return false;
    }
    sqlite3_bind_text(stmt, 1, new_value, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, account_id);
    sqlite3_bind_int(stmt, 3, user_id);
    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Update failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return false;
    }
    sqlite3_finalize(stmt);
    return sqlite3_changes(db) > 0;
}

static void update_account_number(User *user, int account_id)
{
    char account_id_input[50];
    int new_account_id;

    while (1)
    {
        printf("Enter new account number: ");
        scanf("%49s", account_id_input);
        account_id_input[sizeof(account_id_input) - 1] = '\0';
        if (!validation_account_id(account_id_input))
        {
            printf("Invalid account number. Use digits only.\n");
            continue;
        }
        new_account_id = atoi(account_id_input);
        if (new_account_id == account_id)
        {
            printf("New account number must be different.\n");
            continue;
        }
        if (!account_id_available(new_account_id))
        {
            printf("This account number is already in use.\n");
            continue;
        }
        break;
    }

    if (update_account_field_int(account_id, user->id, "account_id",
            new_account_id))
    {
        printf("Account number updated successfully.\n");
    }
    else
    {
        printf("Failed to update account number.\n");
    }
}

static void update_country(User *user, int account_id)
{
    char country[50];

    while (1)
    {
        printf("Enter new country: ");
        scanf("%49s", country);
        country[sizeof(country) - 1] = '\0';
        if (validation_required(country))
        {
            break;
        }
        printf("Country is required.\n");
    }

    if (update_account_field_text(account_id, user->id, "country", country))
    {
        printf("Country updated successfully.\n");
    }
    else
    {
        printf("Failed to update country.\n");
    }
}

static void update_phone(User *user, int account_id)
{
    char phone[50];

    while (1)
    {
        printf("Enter new phone: ");
        scanf("%49s", phone);
        phone[sizeof(phone) - 1] = '\0';
        if (validation_required(phone))
        {
            break;
        }
        printf("Phone is required.\n");
    }

    if (update_account_field_text(account_id, user->id, "phone", phone))
    {
        printf("Phone updated successfully.\n");
    }
    else
    {
        printf("Failed to update phone.\n");
    }
}

void update_info_account(User *user)
{
    int account_id;
    int field_choice;

    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Update account information :\n\n");
    printf("====================================\n");
    get_records(user);
    printf("\n");

    account_id = select_account_id(user);
    field_choice = select_updated_field();
    if (field_choice == 1)
    {
        update_account_number(user, account_id);
    }
    else if (field_choice == 2)
    {
        update_country(user, account_id);
    }
    else
    {
        update_phone(user, account_id);
    }
    enter_to_continue();
}
