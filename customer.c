#include "common.h"
#include <ctype.h>

static void trimNewline(char s[])
{
    int len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

static int isValidPhone(char phone[])
{
    int i;
    if (strlen(phone) != 11)
        return 0;
    for (i = 0; i < 11; i++)
        if (!isdigit((unsigned char)phone[i]))
            return 0;
    return 1;
}

static int findCustomer(char phone[], char nameOut[])
{
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    char line[120], ph[15], nm[50];
    int id;

    if (fp == NULL)
        return 0;
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%d|%14[^|]|%49[^\n]", &id, ph, nm) == 3 &&
            strcmp(ph, phone) == 0)
        {
            if (nameOut != NULL)
                strcpy(nameOut, nm);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static int nextCustomerId()
{
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    char line[120], ph[15], nm[50];
    int id, max = 0;

    if (fp == NULL)
        return 1;
    while (fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%14[^|]|%49[^\n]", &id, ph, nm) == 3 && id > max)
            max = id;
    fclose(fp);
    return max + 1;
}

void registerCustomer()
{
    Customer c;
    char buffer[50];
    FILE *fp;

    printf("Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    trimNewline(c.name);
    if (strlen(c.name) == 0 || strchr(c.name, '|') != NULL)
    {
        printf("Invalid name.\n");
        return;
    }

    printf("Phone (11 digits): ");
    fgets(buffer, sizeof(buffer), stdin);
    trimNewline(buffer);
    if (!isValidPhone(buffer))
    {
        printf("Invalid phone.\n");
        return;
    }
    strcpy(c.phone, buffer);

    if (findCustomer(c.phone, NULL))
    {
        printf("Already registered.\n");
        return;
    }

    c.id = nextCustomerId();
    fp = fopen(CUSTOMER_FILE, "a");
    if (fp == NULL)
    {
        printf("File error.\n");
        return;
    }
    fprintf(fp, "%d|%s|%s\n", c.id, c.phone, c.name);
    fclose(fp);
    printf("Registration successful. You can now log in.\n");
}

int loginCustomer(char phone[])
{
    char entered[50];

    printf("Phone: ");
    fgets(entered, sizeof(entered), stdin);
    trimNewline(entered);

    if (findCustomer(entered, NULL))
    {
        strcpy(phone, entered);
        printf("Login successful.\n");
        return 1;
    }
    printf("Not found.\n");
    return 0;
}
