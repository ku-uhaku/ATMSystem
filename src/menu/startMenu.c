#include "header.h"

void _welcome_menu(void)
{
    clear_screen();
    printf("===============! ATM !===============");
    printf("\n\n");
    printf(" -->> Feal Free to login / register :"); 
    printf("\n\n");
    printf("====================================");
    printf("\n");
    printf(">> [ 1 ] Login");
    printf("\n");
    printf(">> [ 2 ] Register");
    printf("\n");
    printf(">> [ 3 ] Exit");
    printf("\n");
    printf("====================================");
    printf("\n");
}



User start_menu(void)
{
    _welcome_menu();
    int choice = insert_option();
    switch (choice)
    {
        case 1:
            return login_user();
        case 2:
            return register_user();
        case 3:
            printf("Exiting the program...\n");
            enter_to_continue();
            exit(0);
        default:
            printf("Invalid option. Please try again.\n");
            enter_to_continue();
            return start_menu();
    }
}
