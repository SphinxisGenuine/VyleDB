#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
struct bitcask
{
    char key[255];
    long file_postion;
};
struct bitcask arr[1000000];
int arr_count = 0;
int put(char key[], char value[])
{
    FILE *fptr = fopen("mydbfile.txt", "a");

    if (fptr == NULL)
    {
        perror("Error");
        return 1;
    }
    fseek(fptr, 0, SEEK_END);
    long curr = ftell(fptr);
    if (arr_count < 1000000)
    {
        snprintf(arr[arr_count].key, sizeof(arr[arr_count].key), "%s", key);
        arr[arr_count].file_postion = curr;
        arr_count++;
    }
    fprintf(fptr, "%s %s\n", key, value);
    fclose(fptr);
    return 0;
}
int get(char key[])
{
    FILE *fptr = fopen("mydbfile.txt", "r");
    if (fptr == NULL)
    {
        perror("Error");
        return 1;
    }

    char buf[255], k[255], v[255];
    char latest[255] = "";
    int found = 0;

    long pos = -1;
    for (int i = arr_count - 1; i >= 0; i--)
    {
        if (strcmp(arr[i].key, key) == 0)
        {
            pos = arr[i].file_postion;
            break;
        }
    }

    if (pos != -1 && fseek(fptr, pos, SEEK_SET) == 0)
    {
        if (fgets(buf, sizeof(buf), fptr) && sscanf(buf, "%254s %254s", k, v) == 2)
        {
            strcpy(latest, v);
            found = 1;
        }
    }

    fclose(fptr);

    if (found)
    {

        printf("\nThe  value of the key is ");
        printf("%s\n", latest);
        return 0;
    }

    printf("Key not found\n");
    return 1;
}
void putmillion()
{
    FILE *fptr = fopen("mydbfile.txt", "a");
    int d;
    for (int i = 0; i < 1000000; i++)
    {
        char str[50];
        char str2[50];
        sprintf(str2, "%d", i);
        sprintf(str, "%f", i * 0.5342);
        fprintf(fptr, "%s %s\n", str2, str);
    }

    fclose(fptr);
}
int main(int argc, char *argv[])
{
    put("cappe", "bllue");
    get("cappe");

    clock_t start = clock();
    int d;

    //  putm();

    {
        char str3[50];

        sprintf(str3, "%d", 999999);
        d = get(str3);
    }
    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken for puts: %.3f seconds\n", elapsed);

    return 0;
}