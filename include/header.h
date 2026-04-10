#ifndef HEADER_H
#define HEADER_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>                                                     
#include <stdbool.h>        
#include <ctype.h>
#include <sqlite3.h>

extern sqlite3 *db;

typedef struct {
    int id;
    char username[50];
    char password[50];
    bool isAuth;
} User; 

typedef struct {
    int id;
    int user_id;
    char username[50];
    int account_id;
    char date_created[50];
    char country[50];
    char phone[50];
    char balance[50];
    char account_type[50];
} Record;

void atm(void);
User start_menu(void);
User login_user(void);
User register_user(void);
void clear_screen(void);
int insert_option(void);
void enter_to_continue(void);
void escape_click(int menu);
void prompt_input(const char *prompt, char *buffer, size_t size);
void prompt_validated_input(const char *prompt, const char *error_message,
    char *buffer, size_t size, bool (*validate)(const char *));
int prompt_int_in_range(const char *prompt, int min, int max);
double prompt_positive_amount(const char *prompt);
bool validation_required(const char *value);
bool validation_date(const char *date);
bool validation_amount(const char *amount_text);
void connection(void);
void atm_system(User *user);
void create_new_account(User *user);
void list_accounts(User *user);
void get_records(User *user);
void check_account(User *user);
void update_info_account(User *user);
void make_transfare(User *user);
void remove_existing_account(User *user);
void transfer_account_ownership(User *user);
bool check_account_by_id(int account_id, int user_id);
int select_account_id(User *user);
bool validation_account_id(const char *account_id);
#endif
