#include "header.h"

void atm(void)
{
    connection();
    /* Init the start menu */

    User user = start_menu();
    if (user.isAuth) {
        atm_system(&user);
    }
    
    exit(1);
}
