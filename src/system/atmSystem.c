#include "header.h"

void _system_menu(void)
{
    clear_screen();
    printf("===============! ATM !===============");
    printf("\n\n");
    printf(" -->> ATM options :");
    printf("\n\n");
    printf("====================================");
    printf("\n");
    printf(">> [ 1 ] Create new account");
    printf("\n");
    printf(">> [ 2 ] Update information of account");
    printf("\n");
    printf(">> [ 3 ] Check account");
    printf("\n");
    printf(">> [ 4 ] List accounts");
    printf("\n");
    printf(">> [ 5 ] Make transfare");
    printf("\n");
    printf(">> [ 6 ] Remove existing account");
    printf("\n");
    printf(">> [ 7 ] Transfer ownership");
    printf("\n");
    printf(">> [ 8 ] Exit");
    printf("\n");
    printf("====================================");
    printf("\n");
}

void atm_system(User *user)
{
    int choice;

    while (1)
    {
        _system_menu();
        choice = insert_option();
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
                printf("Invalid option. Please try again.\n");
                enter_to_continue();
                break;
        }
    }
}
