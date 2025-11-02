#include <stdio.h>
#include <string.h>

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount)
{
    if (*bookCount >= 100)
    {
        printf("Inventory full! Cannot add more books.\n");
        return;
    }

    printf("Enter ISBN of Book: ");
    scanf("%d", &isbns[*bookCount]);

    printf("Enter Book title: ");
    getchar();
    fgets(titles[*bookCount], 50, stdin);
    titles[*bookCount][strcspn(titles[*bookCount], "\n")] = 0;

    printf("Enter Book price: ");
    scanf("%f", &prices[*bookCount]);

    printf("Enter Book quantity: ");
    scanf("%d", &quantities[*bookCount]);
    (*bookCount)++;
    printf("Book added successfully!\n");
}
void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount)
{
    int searchISBN, copies, found = 0;

    if (bookCount == 0)
    {
        printf("Inventory is empty! No books available for sale.\n");
        return;
    }

    printf("Enter ISBN to process sale: ");
    scanf("%d", &searchISBN);

    for (int i = 0; i < bookCount; i++)
    {
        if (isbns[i] == searchISBN)
        {
            found = 1;

            printf("Book found: %s\n", titles[i]);
            printf("Current stock: %d\n", quantities[i]);
            printf("Enter number of copies to sell: ");
            scanf("%d", &copies);

            if (copies <= 0)
            {
                printf("Error: Number of copies must be positive!\n");
                return;
            }

            if (copies > quantities[i])
            {
                printf("Error: Not enough stock! Only %d copies available.\n", quantities[i]);
                return;
            }

            quantities[i] = quantities[i] - copies;
            float totalAmount = copies * prices[i];

            printf("Sale processed successfully done!\n");
            printf("Sold %d copies of '%s'\n", copies, titles[i]);
            printf("Total amount: $%.2f\n", totalAmount);
            printf("Remaining stock: %d\n", quantities[i]);

            return;
        }
    }

    if (!found)
    {
        printf("Error: Book with ISBN %d not found in inventory. Check the ISBN number\n", searchISBN);
    }
}

void stockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount)
{
    int found = 0;
    printf("\n=== LOW STOCK REPORT (Quantity < 5) ===\n");
    printf("ISBN\tTitle\t\tQuantity\tPrice\n");
    printf("----\t-----\t\t--------\t-----\n");

    for (int i = 0; i < bookCount; i++)
    {
        if (quantities[i] < 5)
        {
            printf("%d\t%s\t%d\t\t$%.2f\n",isbns[i], titles[i], quantities[i], prices[i]);
            found = 1;
        }
    }
    if (!found)
    {
        printf("No books with low stock. All books have sufficient quantity.\n");
    }
}

int main()
{

    int isbns[100] = {0};
    char titles[100][50] = {0};
    float prices[100] = {0};
    int quantities[100] = {0};
    int opertaion, bookCount = 3;

    while (1)
    {
        printf("Main Menu\n Select the operation you want to perform\n1 for Add new Book\n 2 for Process a Sale\n Generate low Stock Report\n 4 for Exit\n");
        scanf("%d", &opertaion);
        if (opertaion <= 0 || opertaion > 4)
        {
            printf("Wrong Input");
            break;
        }

        switch (opertaion)
        {
        case 1:
            addNewBook(isbns, titles, prices, quantities, &bookCount);
            break;
        case 2:
            processSale(isbns, titles, prices, quantities, bookCount);
            break;
        case 3:
            stockReport(isbns, titles, prices, quantities, bookCount);
            break;
        case 4:
            printf("Good Bye");
            return;
            break;
        default:
            printf("Invalid Input");
            break;
        }
        return 1;
    }
}