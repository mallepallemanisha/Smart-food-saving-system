#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX_RECORDS 100

struct Food
{
    int id;
    char donor[50];
    char food[50];
    char category[30];
    int quantity;
    char location[50];
    char expiry[20];
    char status[20];
    char receiver[50];
};

struct Food f[MAX_RECORDS];

int count = 0;
int nextId = 1;

/* ---------------- FILE FUNCTIONS ---------------- */

void saveToFile()
{
    FILE *fp = fopen("fooddata.dat", "wb");

    if(fp == NULL)
    {
        printf("File Error!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(&nextId, sizeof(int), 1, fp);
    fwrite(f, sizeof(struct Food), count, fp);

    fclose(fp);
}

void loadFromFile()
{
    FILE *fp = fopen("fooddata.dat", "rb");

    if(fp == NULL)
    {
        return;
    }

    fread(&count, sizeof(int), 1, fp);
    fread(&nextId, sizeof(int), 1, fp);
    fread(f, sizeof(struct Food), count, fp);

    fclose(fp);
}

/* ---------------- ADMIN LOGIN ---------------- */

int adminLogin()
{
    char username[30];
    char password[30];
    char ch;
    int i = 0;

    printf("\n===== ADMIN LOGIN =====\n");

    printf("Enter Username: ");
    scanf(" %29[^\n]", username);

    printf("Enter Password: ");

    while((ch = getch()) != 13)
    {
        if(ch == 8)
        {
            if(i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else
        {
            password[i] = ch;
            i++;
            printf("*");
        }
    }

    password[i] = '\0';

    if(strcmp(username, "admin") == 0 &&
       strcmp(password, "1234") == 0)
    {
        printf("\n\nLogin Successful!\n");
        return 1;
    }

    printf("\n\nInvalid Login!\n");
    return 0;
}

/* ---------------- DONATE FOOD ---------------- */

void donateFood()
{
    if(count >= MAX_RECORDS)
    {
        printf("\nStorage Full!\n");
        return;
    }

    printf("\n===== DONATE FOOD =====\n");

    f[count].id = nextId++;

    printf("Enter Donor Name: ");
    scanf(" %49[^\n]", f[count].donor);

    printf("Enter Food Name: ");
    scanf(" %49[^\n]", f[count].food);

    printf("Enter Food Category: ");
    scanf(" %29[^\n]", f[count].category);

    do
    {
        printf("Enter Quantity: ");
        scanf("%d", &f[count].quantity);

        if(f[count].quantity <= 0)
        {
            printf("Quantity must be greater than 0!\n");
        }

    } while(f[count].quantity <= 0);

    printf("Enter Location: ");
    scanf(" %49[^\n]", f[count].location);

    printf("Enter Expiry Date (DD/MM/YYYY): ");
    scanf(" %19[^\n]", f[count].expiry);

    strcpy(f[count].status, "Available");
    strcpy(f[count].receiver, "Not Assigned");

    count++;

    saveToFile();

    printf("\nFood Donated Successfully!\n");
}

/* ---------------- VIEW FOOD ---------------- */

void viewFood()
{
    int i;

    if(count == 0)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n===== FOOD RECORDS =====\n");

    for(i = 0; i < count; i++)
    {
        printf("\n----------------------------------\n");

        printf("Food ID      : %d\n", f[i].id);
        printf("Donor Name   : %s\n", f[i].donor);
        printf("Food Name    : %s\n", f[i].food);
        printf("Category     : %s\n", f[i].category);
        printf("Quantity     : %d\n", f[i].quantity);
        printf("Location     : %s\n", f[i].location);
        printf("Expiry Date  : %s\n", f[i].expiry);
        printf("Status       : %s\n", f[i].status);
        printf("Receiver     : %s\n", f[i].receiver);
    }
}

/* ---------------- AVAILABLE FOOD ---------------- */

void availableFood()
{
    int i;
    int found = 0;

    printf("\n===== AVAILABLE FOOD =====\n");

    for(i = 0; i < count; i++)
    {
        if(f[i].quantity > 0)
        {
            printf("\n----------------------------------\n");

            printf("Food ID            : %d\n", f[i].id);
            printf("Food Name          : %s\n", f[i].food);
            printf("Available Quantity : %d\n", f[i].quantity);
            printf("Location           : %s\n", f[i].location);

            found = 1;
        }
    }

    if(found == 0)
    {
        printf("\nNo Available Food Found!\n");
    }
}

/* ---------------- SEARCH FOOD ---------------- */

void searchByFoodName()
{
    char name[50];
    int i;
    int found = 0;

    printf("\nEnter Food Name: ");
    scanf(" %49[^\n]", name);

    for(i = 0; i < count; i++)
    {
        if(strcmp(f[i].food, name) == 0)
        {
            printf("\n----------------------------------\n");

            printf("Food ID    : %d\n", f[i].id);
            printf("Donor Name : %s\n", f[i].donor);
            printf("Quantity   : %d\n", f[i].quantity);
            printf("Location   : %s\n", f[i].location);
            printf("Status     : %s\n", f[i].status);

            found = 1;
        }
    }

    if(found == 0)
    {
        printf("\nFood Not Found!\n");
    }
}

/* ---------------- VIEW MY DONATIONS ---------------- */

void viewMyDonations()
{
    char donorName[50];
    int i;
    int found = 0;

    printf("\nEnter Donor Name: ");
    scanf(" %49[^\n]", donorName);

    printf("\n===== MY DONATIONS =====\n");

    for(i = 0; i < count; i++)
    {
        if(strcmp(f[i].donor, donorName) == 0)
        {
            printf("\n----------------------------------\n");

            printf("Food ID      : %d\n", f[i].id);
            printf("Food Name    : %s\n", f[i].food);
            printf("Category     : %s\n", f[i].category);
            printf("Quantity     : %d\n", f[i].quantity);
            printf("Location     : %s\n", f[i].location);
            printf("Expiry Date  : %s\n", f[i].expiry);
            printf("Status       : %s\n", f[i].status);
            printf("Receiver     : %s\n", f[i].receiver);

            found = 1;
        }
    }

    if(found == 0)
    {
        printf("\nNo Donations Found!\n");
    }
}

/* ---------------- ACCEPT FOOD ---------------- */

void acceptFood()
{
    int id;
    int i;
    int acceptedQty;
    char receiver[50];

    printf("\nEnter Food ID to Accept: ");
    scanf("%d", &id);

    for(i = 0; i < count; i++)
    {
        if(f[i].id == id)
        {
            if(f[i].quantity > 0)
            {
                printf("Enter Receiver/NGO Name: ");
                scanf(" %49[^\n]", receiver);

                printf("Available Quantity = %d\n", f[i].quantity);

                printf("Enter Quantity Required: ");
                scanf("%d", &acceptedQty);

                if(acceptedQty <= 0)
                {
                    printf("\nInvalid Quantity!\n");
                    return;
                }

                if(acceptedQty > f[i].quantity)
                {
                    printf("\nNot Enough Food Available!\n");
                    return;
                }

                f[i].quantity = f[i].quantity - acceptedQty;

                strcpy(f[i].receiver, receiver);

                if(f[i].quantity == 0)
                {
                    strcpy(f[i].status, "Accepted");
                }
                else
                {
                    strcpy(f[i].status, "Available");
                }

                saveToFile();

                printf("\nFood Accepted Successfully!\n");
                printf("Remaining Quantity = %d\n", f[i].quantity);
            }
            else
            {
                printf("\nFood Not Available!\n");
            }

            return;
        }
    }

    printf("\nInvalid Food ID!\n");
}

/* ---------------- DELETE FOOD ---------------- */

void deleteFood()
{
    int id;
    int i, j;
    char confirm;

    printf("\nEnter Food ID to Delete: ");
    scanf("%d", &id);

    printf("Are You Sure? (Y/N): ");
    scanf(" %c", &confirm);

    if(confirm != 'Y' && confirm != 'y')
    {
        printf("\nDeletion Cancelled!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        if(f[i].id == id)
        {
            for(j = i; j < count - 1; j++)
            {
                f[j] = f[j + 1];
            }

            count--;

            saveToFile();

            printf("\nRecord Deleted Successfully!\n");
            return;
        }
    }

    printf("\nInvalid Food ID!\n");
}

/* ---------------- TOTAL RECORDS ---------------- */

void totalRecords()
{
    printf("\nTotal Food Records = %d\n", count);
}

/* ---------------- ADMIN MENU ---------------- */

void adminMenu()
{
    int choice;

    if(adminLogin() == 0)
    {
        return;
    }

    while(1)
    {
        printf("\n====================================\n");
        printf("            ADMIN MENU\n");
        printf("====================================\n");

        printf("1. View All Food Records\n");
        printf("2. Delete Food Record\n");
        printf("3. Total Food Records\n");
        printf("4. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                viewFood();
                break;

            case 2:
                deleteFood();
                break;

            case 3:
                totalRecords();
                break;

            case 4:
                return;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}

/* ---------------- DONOR MENU ---------------- */

void donorMenu()
{
    int choice;

    while(1)
    {
        printf("\n====================================\n");
        printf("            DONOR MENU\n");
        printf("====================================\n");

        printf("1. Donate Food\n");
        printf("2. View My Donations\n");
        printf("3. Search Food By Name\n");
        printf("4. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                donateFood();
                break;

            case 2:
                viewMyDonations();
                break;

            case 3:
                searchByFoodName();
                break;

            case 4:
                return;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}

/* ---------------- RECEIVER MENU ---------------- */

void receiverMenu()
{
    int choice;
    char loginId[50];

    printf("\n===== RECEIVER LOGIN =====\n");

    printf("Enter Receiver Login ID: ");
    scanf(" %49[^\n]", loginId);

    printf("\nLogin Successful!\n");
    printf("Welcome %s\n", loginId);

    while(1)
    {
        printf("\n====================================\n");
        printf("          RECEIVER MENU\n");
        printf("====================================\n");

        printf("1. View Available Food\n");
        printf("2. Search Food By Name\n");
        printf("3. Accept Food\n");
        printf("4. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                availableFood();
                break;

            case 2:
                searchByFoodName();
                break;

            case 3:
                acceptFood();
                break;

            case 4:
                return;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}

/* ---------------- MAIN FUNCTION ---------------- */

int main()
{
    int roleChoice;

    loadFromFile();

    while(1)
    {
        printf("\n====================================\n");
        printf("      SMART FOOD SAVING SYSTEM\n");
        printf("====================================\n");

        printf("1. Admin Login\n");
        printf("2. Donor\n");
        printf("3. Receiver / NGO\n");
        printf("4. Exit\n");

        printf("\nSelect Your Role: ");
        scanf("%d", &roleChoice);

        switch(roleChoice)
        {
            case 1:
                adminMenu();
                break;

            case 2:
                donorMenu();
                break;

            case 3:
                receiverMenu();
                break;

            case 4:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}