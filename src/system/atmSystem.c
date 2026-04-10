#include "header.h"

static void show_system_menu(void)
{
    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> ATM options:\n\n");
    printf("====================================\n");
    printf(">> [ 1 ] Create new account\n");
    printf(">> [ 2 ] Update account information\n");
    printf(">> [ 3 ] Check account details\n");
    printf(">> [ 4 ] List accounts\n");
    printf(">> [ 5 ] Make transaction\n");
    printf(">> [ 6 ] Remove existing account\n");
    printf(">> [ 7 ] Transfer ownership\n");
    printf(">> [ 8 ] Exit\n");
    printf("====================================\n");
}

void atm_system(User *user)
{
    int choice;

    while (1)
    {
        show_system_menu();
        choice = prompt_int_in_range(">> Insert your option : ", 1, 8);
        switch (choice)
        {
            case 1:
                create_new_account(user);
                break;
            case 2:
                update_info_account(user);
                break;
            case 3:
                check_account(user);
                break;
            case 4:
                list_accounts(user);
                break;
            case 5:
                make_transfare(user);
                break;
            case 6:
                remove_existing_account(user);
                break;
            case 7:
                transfer_account_ownership(user);
                break;
            case 8:
                printf("Exiting the program...\n");
                enter_to_continue();
                exit(0);
            default:
                break;
        }
    }
}
