#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


void searchdata()
{
    const char *s[] = {
        "india", "london", "japan", "china",
        "sir lanka", "brazil", "russia",
        "argentina", "ireland", "belgium"
    };

    int len = sizeof(s) / sizeof(s[0]);

    char *str = calloc(100, sizeof(char));

    if (str == NULL)
    {
        printf("Memory allocation failed");
        return;
    }

    printf("Enter the country name : ");

    if (fgets(str, 100, stdin) == NULL)
    {
        free(str);
        return;
    }

    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = (char)tolower((unsigned char)str[i]);
    }

    printf("\n -> %s\n", str);

    // Linear search
    for (int i = 0; i < len; i++)
    {
        if (strcmp(s[i], str) == 0)
        {
            printf("Country found! : %s", str);
            free(str);
            return;
        }
    }

    printf("Country not found!");

    free(str);
}

int main(void)
{
    char str1[] = "Hello World!";
    //(Character)Array way to print the string
    printf("Array approach to display the String %s\n", str1);
    // Pointer way
    char buffer[50] = "Pointer attach with";
    // Small doubt what if we want to pass the address of it .
    // char *strc = &buffer;
    // It works but its not compatible pointer type .
    char *strc = buffer;
    char *str2 = " Pointer";
    printf("Pointer approach to display the String %s\n", str2);
    // String Function Application
    // String append
    strcat(strc, str2);
    printf("String concat : %s\n", strc);
    // String copy
    strcpy(strc, str2);
    printf("String copy : %s\n", strc);
    // 1. 1st way to get string
    // printf("Enter : ");
    // int i = 0;
    // char sentence[80];
    // char c;
    // while ((c = getchar()) != '\n')
    // {
    //     sentence[i++] = c;
    // }
    // sentence[i + 1] = '\0';
    // printf("String : %s\n", sentence);
    // // 2.2nd way
    char *strp1 = (char *)malloc(101 * sizeof(char));
    if (strp1 == NULL)
    {
        printf("Memmory allocation failed!");
    }
    // printf("Enter the text : ");
    // fgets(strp1, 100, stdin);
    // printf("Text : %s", strp1);
    // 3.3rd way
    // printf("Enter the text : ");
    // scanf("%s", strp1);
    // printf("Enter the text : ");
    // scanf("%s", strp1);
    // printf("Text : %s", strp1);
    // compare str
    typedef const char *const cmpunit;
    cmpunit strc1 = "Mayank";
    cmpunit strc2 = "Akshat";
    printf("Compare return value : %d\n", strcmp(strc1, strc2));
    printf("Compare return value : %d\n", strcmp(strc2, strc1));
    printf("Compare return value : %d\n", strcmp(strc1, "Mayank"));
    searchdata();
    return 0;
}