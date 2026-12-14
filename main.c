#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_SIZE 1500007

struct bitcask
{
    char key[255];
    long file_postion;
    int used;
};

struct bitcask *arr = NULL;

int init_table(void)
{
    arr = calloc(TABLE_SIZE, sizeof(struct bitcask));
    if (arr == NULL)
    {
        perror("Failed to allocate index table");
        return 1;
    }
    return 0;
}

// calculate hash function
unsigned long hash(const char key[])
{
    unsigned long h = 5381;
    for (int i = 0; key[i] != '\0'; i++)
    {
        h = (h * 33) + (unsigned char)key[i];
    }
    return h;
}

int index_upsert(const char key[], long pos)
{
    unsigned long idx = hash(key) % TABLE_SIZE;
    for (int count = 0; count < TABLE_SIZE; count++)
    {
        unsigned long slot = (idx + count) % TABLE_SIZE;
        if (arr[slot].used == 0)
        {
            arr[slot].used = 1;
            snprintf(arr[slot].key, sizeof(arr[slot].key), "%s", key);
            arr[slot].file_postion = pos;
            return 0;
        }
        if (strcmp(arr[slot].key, key) == 0)
        {
            arr[slot].file_postion = pos;
            return 0;
        }
    }
    return 1; // table is full
}

int load_index(void)
{
    FILE *fptr = fopen("mydbfile.txt", "rb");
    if (fptr == NULL)
    {
        if (errno == ENOENT)
        {
            return 0; // Fresh database, no data file yet
        }
        perror("Error");
        return 1;
    }

    char buf[512], k[255], v[255];
    while (1)
    {
        long pos = ftell(fptr);
        if (pos == -1L)
        {
            perror("ftell failed");
            fclose(fptr);
            return 1;
        }

        if (fgets(buf, sizeof(buf), fptr) == NULL)
        {
            break;
        }

        if (sscanf(buf, "%254s %254s", k, v) == 2)
        {
            if (index_upsert(k, pos) != 0)
            {
                fprintf(stderr, "Hash table is full while loading index\n");
                fclose(fptr);
                return 1;
            }
        }
    }

    fclose(fptr);
    return 0;
}

int put(char key[], char value[])
{
    FILE *fptr = fopen("mydbfile.txt", "ab");
    if (fptr == NULL)
    {
        perror("Error");
        return 1;
    }

    fseek(fptr, 0, SEEK_END);
    long curr = ftell(fptr);

    if (index_upsert(key, curr) != 0)
    {
        fprintf(stderr, "Hash table is full, cannot insert '%s'\n", key);
        fclose(fptr);
        return 1;
    }

    fprintf(fptr, "%s %s\n", key, value);
    fclose(fptr);
    return 0;
}

int get(char key[])
{
    FILE *fptr = fopen("mydbfile.txt", "rb");
    if (fptr == NULL)
    {
        perror("Error");
        return 1;
    }

    char buf[512], k[255], v[255];
    char latest[255] = "";
    int found = 0;

    unsigned long idx = hash(key) % TABLE_SIZE;
    for (int count = 0; count < TABLE_SIZE; count++)
    {
        unsigned long slot = (idx + count) % TABLE_SIZE;

        if (arr[slot].used == 0)
        {
            break;
        }

        if (strcmp(arr[slot].key, key) == 0)
        {
            long pos = arr[slot].file_postion;
            if (pos != -1 && fseek(fptr, pos, SEEK_SET) == 0)
            {
                if (fgets(buf, sizeof(buf), fptr) && sscanf(buf, "%254s %254s", k, v) == 2)
                {
                    strcpy(latest, v);
                    found = 1;
                }
            }
            break;
        }
    }

    fclose(fptr);

    if (found)
    {
        printf("The value of '%s' is %s\n", key, latest);
        return 0;
    }

    printf("Key '%s' not found\n", key);
    return 1;
}

void putmillion(void)
{
    FILE *fptr = fopen("mydbfile.txt", "wb");
    if (fptr == NULL)
    {
        perror("Error");
        return;
    }

    for (int i = 0; i < 1000000; i++)
    {
        char key[50];
        char val[50];
        sprintf(key, "%d", i);
        sprintf(val, "%f", i * 0.5342);

        long curr = ftell(fptr);
        if (index_upsert(key, curr) != 0)
        {
            fprintf(stderr, "Index full at record %d\n", i);
            break;
        }
        fprintf(fptr, "%s %s\n", key, val);
    }

    fclose(fptr);
}

int main(void)
{
    if (init_table() != 0)
    {
        return 1;
    }

    // Rebuild index once at startup from existing mydbfile.txt
    clock_t start = clock();
    if (load_index() != 0)
    {
        free(arr);
        return 1;
    }
    clock_t end = clock();
    printf("Time taken to load_index(): %.3f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Uncomment below to overwrite mydbfile.txt with a fresh 1M-record dataset:
    // putmillion();

    start = clock();
    get("0");
    end = clock();
    printf("Time taken for get(\"0\") [1st record]: %.6f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    get("999999");
    end = clock();
    printf("Time taken for get(\"999999\") [1Mth record]: %.6f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Basic put / update / missing key checks
    put("cappe", "bllue");
    put("cappe", "green");
    get("cappe");
    get("missing_key");

    free(arr);
    return 0;
}