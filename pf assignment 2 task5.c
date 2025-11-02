#include <stdio.h>
#include <string.h>

void reverseString(char str[]) {
    int i, j;
    char temp;
    j = strlen(str) - 1;
    for (i = 0; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

char toggleBits(char ch) {
    ch ^= (1 << 1);  
    ch ^= (1 << 4);  
    return ch;
}

void encodeMessage(char message[]) {
    int i;
    reverseString(message);  

    for (i = 0; message[i] != '\0'; i++) {
        message[i] = toggleBits(message[i]); 
    }

    printf("\nYour encoded text is: %s\n", message);
}

void decodeMessage(char message[]) {
    int i;

    for (i = 0; message[i] != '\0'; i++) {
        message[i] = toggleBits(message[i]);
    }

    reverseString(message);

    printf("\nDecoded message output: %s\n", message);
}

int main() {
    char message[200];
    int choice;

    printf("===== TCS Confidential Message Tool =====\n");

    do {
        printf("\n------------- MAIN MENU -------------\n");
        printf("1. Encode a Message\n");
        printf("2. Decode a Message\n");
        printf("0. Exit Program\n");
        printf("--------------------------------------\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar();  

        switch (choice) {
            case 1:
                printf("Enter the message you want to encode: ");
                gets(message);
                encodeMessage(message);
                break;

            case 2:
                printf("Enter the message you want to decode: ");
                gets(message);
                decodeMessage(message);
                break;

            case 0:
                printf("Closing application... Have a great day!\n");
                break;

            default:
                printf("Invalid input! Please choose a valid option.\n");
        }

    } while (choice != 0);

    return 0;
}

