#include "header.h"

static void show_welcome_menu(void)
{
    clear_screen();
    printf("===============! ATM !===============\n\n");
    printf(" -->> Feel free to login or register:\n\n");
    printf("====================================\n");
    printf(">> [ 1 ] Login\n");
    printf(">> [ 2 ] Register\n");
    printf(">> [ 3 ] Exit\n");
    printf("====================================\n");
}

User start_menu(void)
{
    int choice;

    while (1)
    {
        show_welcome_menu();
        choice = prompt_int_in_range(">> Insert your option : ", 1, 3);
        if (choice == 1)
        {
            return login_user();
        }
        if (choice == 2)
        {
            return register_user();
        }

        printf("Exiting the program...\n");
        enter_to_continue();
        exit(0);
    }
}
