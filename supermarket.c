#include<stdio.h>

char name[100];
int cnic;
float totalAmount = 0;
float discountAmount = 0;

void customerDetails(){
    printf("=== SuperMarket ===\n");
    printf("Enter Customer's name\n");
    scanf(" %[^\n]", name);
    printf("Enter Customer's CNIC number: ");
    scanf("%d", &cnic);
}

void inventory(int proCode[], int quantity[], float price[], int count){
    printf("=== Inventory ===\n");
    printf("productCode\tQuantity\tPrice\n");
    printf("-----------\t--------\t-----\n");

    for (int i = 0; i < count ; i++)
    {
       printf("%d\t\t%d\t\t$%.2f\n", proCode[i], quantity[i], price[i]);
    }
    
}

void purchase(int proCode[], int quantity[], float price[], int count){
    int purchase, reqQuantity;
    printf("Which Item you want to purchase. Enter it's Product Code\n");
    scanf("%d", &purchase);
    printf("Enter the Quantity");
    scanf("%d", &reqQuantity);
    int available = 0;
    for (int i = 0; i < count; i++)
    {
        if (purchase == proCode[i])
        {
           if (quantity[i] >= reqQuantity)
           {
             quantity[i] = quantity[i] -reqQuantity;
             totalAmount += price[i] * reqQuantity;
            printf("Purchase successful! Added to bill: $%.2f\n", price[i] * reqQuantity);
           }
           else{
            printf("Required Quantity is not Avaible, %d is the quantity of the product", quantity[i]);
           }  
           break;  
        }
    }
    if (!available)
    {
        printf("This Item is not in our list");
    }
    
    
}
void addToCart(int proCode[], int quantity[], float price[], int count){
     int cartItem, reqQuantity;
    printf("Which Item you want to add to Cart. Enter it's Product Code\n");
    scanf("%d", &cartItem);
    printf("Enter the Quantity: ");
    scanf("%d", &reqQuantity);
    int available = 0;
    for (int i = 0; i < count; i++)
    {
        if (cartItem == proCode[i])
        {
           if (quantity[i] >= reqQuantity)
           {
            quantity[i] = quantity[i] - reqQuantity;
            totalAmount += price[i] * reqQuantity; 
             printf("Successfully Added to Cart! Subtotal: $%.2f\n", price[i] * reqQuantity);
           }
           else{
            printf("Required Quantity is not Avaible, %d is the quantity of the product\n", quantity[i]);
           }  
           break; 
        }
    }
    if (!available)
    {
        printf("This Item is not in our list");
    }
}

void updateInventory(int proCode[], int quantity[], int count, int code, int newQuantity) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (proCode[i] == code) {
            quantity[i] = newQuantity;
            printf("Inventory updated! Product %d new quantity: %d\n", code, newQuantity);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Product %d not found in inventory!\n",code);
    }
}

void totalBill(){
    int promoCode;
    printf("Your Total Bill is %d", totalAmount);
    printf("If you have Voucher so avail Eid 2025's promo code(press 1 for yes & 0 for No)");
    scanf("%d", &promoCode);
    if (promoCode == 1)
    {
        discountAmount = totalAmount * 0.25;
        printf("Discount Applied: $%.2f\n", discountAmount);
        printf("Total Bill after 25%% Discount: $%.2f\n", totalAmount - discountAmount);
    }
    else {
        printf("No discount applied. Total Amount: $%.2f\n", totalAmount);
    }
    
}

void invoice(){
    printf("====== Bill =======");
    printf("Cutomer's Name: %s\n", name);
    printf("Customer's CNIC Number: %d\n", cnic);
    printf("Total Bill without Discount: %.2f\n", totalAmount);
    printf("Total Bill after Discount: %.2f\n", discountAmount);

     if (discountAmount > 0) {
        printf("Discount (25%%): -$%.2f\n", discountAmount);
        printf("Total Bill after Discount: $%.2f\n", totalAmount - discountAmount);
    } else {
        printf("No discount applied\n");
        printf("Final Amount: $%.2f\n", totalAmount);
    }
    printf("=============================\n");
    printf("Thank you for shopping with us!\n");
}

int main(){
    int proCode[100] = {1, 2, 3, 4};
    int quantity[100] = {50, 10, 20, 8};
    float price[100] = {100, 200, 300, 150};
    int count=4;
    int choice;

    customerDetails();

     while(1) {
        printf("\n=== Main Menu ===\n");
        printf("1. Display Inventory\n");
        printf("2. Purchase Item\n");
        printf("3. Add to Cart\n");
        printf("4. Calculate Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Update Inventory (Admin)\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                inventory(proCode, quantity, price, count);
                break;
            case 2:
                purchase(proCode, quantity, price, count);
                break;
            case 3:
                addToCart(proCode, quantity, price, count);
                break;
            case 4:
                totalBill();
                break;
            case 5:
                invoice();
                break;
            case 6: {
                int code, newQuantity;
                printf("Enter product code to update: ");
                scanf("%d", &code);
                printf("Enter new quantity: ");
                scanf("%d", &newQuantity);
                updateInventory(proCode, quantity, count, code, newQuantity);
                break;
            }
            case 7:
                printf("Goodbye! Have a nice day ;)\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}