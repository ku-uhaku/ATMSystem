#include "header.h"

void atm(void)
{
    User user;

    connection();
    user = start_menu();
    if (user.isAuth)
    {
        atm_system(&user);
    }
}
