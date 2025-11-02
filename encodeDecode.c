#include<stdio.h>
#include<string.h>

char encode[100];
char decode[100];

void encodeStr(){
    printf("Enter string to encode: ");
    scanf(" %[^\n]", encode);
    int length = strlen(encode);

    // reverse string
    for (int i = 0; i < length/2 ; i++)
    {
        char temp = encode[i];
        encode[i] = encode[length - 1 - i];
        encode[length - 1 - i] = temp;
    }
    printf("Reversed String is %s\n", encode);

    // Toggle 2nd & 5th Bit
    
    for (int i = 0; i < length; i++)
    {
        //toggle 2nd bit
        encode[i] = encode[i] ^ (1 << 1); // 0000010
        //toggle 5th bit 
        encode[i] = encode[i] ^ (1 << 4); //000010000
    }
    printf("Encodded String %s\n", encode);
}

void decodeStr(){
     printf("Enter string to Decode: ");
    scanf(" %[^\n]", decode);
    int length = strlen(decode);

    // Toggle 2nd & 5th Bit
    
    for (int i = 0; i < length; i++)
    {
        //toggle 2nd bit
        decode[i] = decode[i] ^ (1 << 1); // 0000010
        //toggle 5th bit 
        decode[i] = decode[i] ^ (1 << 4); //000010000
    }

    // reverse string
    for (int i = 0; i < length/2 ; i++)
    {
        char temp = decode[i];
        decode[i] = decode[length - 1 - i];
        decode[length - 1 - i] = temp;
    }
    printf("Reversed String is %s\n", decode);
    
    printf("Decodded String %s\n", decode);
}

int main(){
    int choice;
    printf("Welcome to TCS\n");
    printf("========================\n");
    while(1){
    printf("Choose which Operation you want to perform\n1. Encode\n2. Decode\n3. Exit\n");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        encodeStr();
        break;
    case 2:
        decodeStr();
        break;
    case 3:
       printf("Exit\n Goodbye!");
       return 0;
    default:
    printf("Invalid Input");
        break;
    }
    }

}