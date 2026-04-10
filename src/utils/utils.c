#include "header.h"
#include <termios.h>

static int read_key(void)
{
    struct termios old_termios;
    struct termios new_termios;
    int ch;

    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
    return ch;
}

void clear_screen(void)
{
    system("clear");
}

int insert_option(void)
{
    int choice;
    printf(">> Insert your option : ");
    scanf("%d", &choice);
    return choice;
}

void enter_to_continue(void)
{
    printf(">> Press Enter to continue...");
    while (getchar() != '\n'); // Clear the input buffer
    getchar(); // Wait for the user to press Enter
}

void escape_click(int menu)
{
    int key;

    printf("\n>> Press ESC to go back...");
    key = read_key();
    if (key == 27 && menu == 1)
    {
        start_menu();
    }
}

bool validation_date(const char *date)
{
    int month;
    int day;
    int year;
    int max_day;

    if (strlen(date) != 10)
    {
        return false;
    }
    if (!isdigit((unsigned char)date[0]) || !isdigit((unsigned char)date[1]) ||
        date[2] != '/' ||
        !isdigit((unsigned char)date[3]) || !isdigit((unsigned char)date[4]) ||
        date[5] != '/' ||
        !isdigit((unsigned char)date[6]) || !isdigit((unsigned char)date[7]) ||
        !isdigit((unsigned char)date[8]) || !isdigit((unsigned char)date[9]))
    {
        return false;
    }
    if (sscanf(date, "%2d/%2d/%4d", &month, &day, &year) != 3)
    {
        return false;
    }
    if (month < 1 || month > 12 || year < 1900)
    {
        return false;
    }
    max_day = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        max_day = 30;
    }
    else if (month == 2)
    {
        max_day = 28;
        if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
        {
            max_day = 29;
        }
    }
    return day >= 1 && day <= max_day;
}

bool validation_account_id(const char *account_id)
{
    size_t i;

    if (account_id[0] == '\0')
    {
        return false;
    }
    for (i = 0; account_id[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)account_id[i]))
        {
            return false;
        }
    }
    return true;
}
