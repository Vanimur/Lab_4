#include <stdio.h>

int main()
{
    FILE *ptrFile = NULL;
    char el;
    ptrFile = fopen("K.txt", "r");
    if (ptrFile){
        while(fscanf(ptrFile, "%c", &el) != -1){
            printf("%c\n", el);
        }
        fclose(ptrFile);
    }
    else{
        printf("Sharik ti balbes!");
    }
    return 0;
}
