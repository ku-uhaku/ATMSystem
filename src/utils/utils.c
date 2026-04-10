#include "header.h"
#include <termios.h>

static void trim_newline(char *value)
{
    size_t length;

    if (value == NULL)
    {
        return;
    }
    length = strlen(value);
    if (length > 0 && value[length - 1] == '\n')
    {
        value[length - 1] = '\0';
    }
}

static void discard_extra_input(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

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

void prompt_input(const char *prompt, char *buffer, size_t size)
{
    while (1)
    {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) == NULL)
        {
            clearerr(stdin);
            continue;
        }
        if (strchr(buffer, '\n') == NULL)
        {
            discard_extra_input();
        }
        trim_newline(buffer);
        return;
    }
}

void prompt_validated_input(const char *prompt, const char *error_message,
    char *buffer, size_t size, bool (*validate)(const char *))
{
    while (1)
    {
        prompt_input(prompt, buffer, size);
        if (validate == NULL || validate(buffer))
        {
            return;
        }
        printf("%s\n", error_message);
    }
}

int prompt_int_in_range(const char *prompt, int min, int max)
{
    char buffer[32];
    char *end_ptr;
    long value;

    while (1)
    {
        prompt_input(prompt, buffer, sizeof(buffer));
        value = strtol(buffer, &end_ptr, 10);
        if (*buffer != '\0' && *end_ptr == '\0' &&
            value >= min && value <= max)
        {
            return (int)value;
        }
        printf("Invalid option. Please try again.\n");
    }
}

double prompt_positive_amount(const char *prompt)
{
    char buffer[50];

    while (1)
    {
        prompt_input(prompt, buffer, sizeof(buffer));
        if (validation_amount(buffer))
        {
            return atof(buffer);
        }
        printf("Invalid amount. Use digits only.\n");
    }
}

int insert_option(void)
{
    return prompt_int_in_range(">> Insert your option : ", 1, 99);
}

void enter_to_continue(void)
{
    char buffer[8];

    printf(">> Press Enter to continue...");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        clearerr(stdin);
    }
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

bool validation_required(const char *value)
{
    return value != NULL && value[0] != '\0';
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

    if (!validation_required(account_id))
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

bool validation_amount(const char *amount_text)
{
    size_t i;
    int dots;

    if (!validation_required(amount_text))
    {
        return false;
    }
    dots = 0;
    for (i = 0; amount_text[i] != '\0'; i++)
    {
        if (amount_text[i] == '.')
        {
            dots++;
            if (dots > 1)
            {
                return false;
            }
        }
        else if (!isdigit((unsigned char)amount_text[i]))
        {
            return false;
        }
    }
    return atof(amount_text) > 0.0;
}
